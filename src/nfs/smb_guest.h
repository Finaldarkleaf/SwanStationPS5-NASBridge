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
        // One optional account bound to an exact IPv4 server and share.
        // Never pass secrets through URLs, logs, or the remote settings UI.
        guest=true;
        FILE *cfg=fopen("/data/swanstation-smb.ini","rb");
        if(cfg) {
            std::string serverName,shareName,login,secret,realm;
            char line[1024];
            bool valid=true;
            while(fgets(line,sizeof(line),cfg)) {
                std::string row(line);
                if(row.size()>=sizeof(line)-1){ valid=false; break; }
                row.erase(row.find_last_not_of("\r\n")+1);
                if(row.empty() || row[0]=='#') continue;
                auto eq=row.find('=');
                if(eq==std::string::npos){ valid=false; break; }
                auto key=row.substr(0,eq), value=row.substr(eq+1);
                if(key=="server") serverName=value;
                else if(key=="share") shareName=value;
                else if(key=="username") login=value;
                else if(key=="password") secret=value;
                else if(key=="domain") realm=value;
                else valid=false;
            }
            valid=valid && !ferror(cfg);
            fclose(cfg);
            if(!valid || serverName.empty() || shareName.empty() || login.empty() || secret.empty()) {
                state="Check swanstation-smb.ini"; return false;
            }
            if(host==serverName && share==shareName) {
                user=login; password=secret; domain=realm; guest=false;
            }
        } else if(errno!=ENOENT) {
            state="Cannot read swanstation-smb.ini"; return false;
        }
        if(!connect(timeout,state)) return false;
        auto* d=smb2_opendir(ctx,folder.c_str()+1);
        if(!d){ state="SMB folder unavailable"; return false; }
        smb2_closedir(ctx,d);
        return true;
    }
};
