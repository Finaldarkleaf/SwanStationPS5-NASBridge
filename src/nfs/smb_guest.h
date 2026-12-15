// SPDX-License-Identifier: GPL-3.0-or-later
// Guest connection adapted from PS5SX2-NASBridge smb/stream.patch.
#include <poll.h>
#include <arpa/inet.h>
#include <smb2/smb2.h>
#include <smb2/libsmb2.h>
extern "C" void nasbridge_smb_phase(void* opaque, const char* step) {
    if (opaque) static_cast<std::atomic<const char*>*>(opaque)->store(step);
}
struct SmbClient {
    int lastError = 0;
    smb2_context* ctx = nullptr;
    std::string host, share, folder, user, password, domain, version = "auto";
    bool guest = false;
    std::atomic<const char*> phase{"starting"};
    static double Now() { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
    ~SmbClient() { reset(); }
    void reset() {
        if (ctx) smb2_destroy_context(ctx);
        ctx = nullptr;
    }
    bool connect(int ms, std::string& state) {
        if (!guest) return attempt(ms,state,false);
        if (version=="auto") {
            version="2";
            if (attempt(ms,state,false)) return true;
            if(lastError==-ECONNREFUSED || lastError==-ENETUNREACH || lastError==-EHOSTUNREACH) return false;
            version="auto";
        }
        if (attempt(ms,state,false)) return true;
        if (lastError != -EACCES && lastError != -EPERM) return false;
        const auto first = state;
        if (attempt(ms,state,true)) return true;
        state = "Guest: " + first + "; anonymous: " + state;
        return false;
    }
    bool attempt(int ms, std::string& state, bool anonymous) {
        lastError = 0;
        phase.store("initializing client");
        reset();
        static std::once_flag once;
        std::call_once(once, [] {
            smb2_set_random_provider([](void* p, size_t n) { arc4random_buf(p,n); return 0; });
        });
        ctx=smb2_init_context();
        if (!ctx) { state="SMB initialization failed"; return false; }
        smb2_set_timeout(ctx,std::max(1,(ms+999)/1000));
        smb2_set_version(ctx,version=="2" ? SMB2_VERSION_ANY2 :
                             version=="3" ? SMB2_VERSION_ANY3 : SMB2_VERSION_ANY);
        smb2_set_authentication(ctx,SMB2_SEC_NTLMSSP);
        // NASBridge Library uses a named guest with a blank password.
        // A null password selects a different, anonymous NTLMSSP session.
        const char* login = guest && !anonymous ? "guest" : user.c_str();
        if (guest) smb2_set_security_mode(ctx,SMB2_NEGOTIATE_SIGNING_ENABLED);
        smb2_set_user(ctx,login);
        smb2_set_password(ctx,anonymous ? nullptr : password.c_str());
        if (!domain.empty()) smb2_set_domain(ctx,domain.c_str());
        smb2_set_sign(ctx,guest ? 0 : 1);
        smb2_set_opaque(ctx,&phase);
        phase.store("IPv4/TCP connection");
        struct Reply { bool done=false; int status=0; } reply;
        auto finish = [](smb2_context*, int code, void*, void* arg) {
            auto* r = static_cast<Reply*>(arg);
            r->status = code;
            r->done = true;
        };
        const double deadline = Now() + (guest ? 3.0 : 5.0);
        int rc = smb2_connect_share_async(ctx,host.c_str(),share.c_str(),login,finish,&reply);
        while (!rc && !reply.done) {
            if (Now() >= deadline) { rc = -ETIMEDOUT; break; }
            pollfd event{smb2_get_fd(ctx),static_cast<short>(smb2_which_events(ctx)),0};
            int ready = poll(&event,1,100);
            if (ready < 0 && errno == EINTR) continue;
            if (ready < 0) { rc = -errno; break; }
            if (ready && smb2_service(ctx,event.revents) < 0 && !reply.done) rc=-EIO;
        }
        if (reply.done) rc=reply.status;
        if (rc) {
            lastError = rc;
            state = std::string(anonymous ? "anonymous " : guest ? "guest " : "user ") +
                phase.load() + " (" + std::to_string(rc) + ")";
            phase.store("closing failed connection");
            reset(); // cancel callbacks before the stack reply goes out of scope
            return false;
        }
        return true;
    }
    bool mount(const std::string& server,const std::string& path,int timeout,std::string& state) {
        host=server;
        const auto end=path.find('/',1);
        share=path.substr(1,end-1);
        folder=end==std::string::npos ? "/" : path.substr(end);
        guest=true;
        if(!connect(timeout,state)) return false;
        auto* d=smb2_opendir(ctx,folder.c_str()+1);
        if(!d){ state="SMB folder unavailable"; return false; }
        smb2_closedir(ctx,d);
        return true;
    }
};
