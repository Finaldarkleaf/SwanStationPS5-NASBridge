// SPDX-License-Identifier: GPL-3.0-or-later
// Adapted from Finaldarkleaf/PS5SX2-NASBridge pack/install.c
// Offline replacement with a retained original directory.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <stdint.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#ifndef DATA
extern int sceKernelSendNotificationRequest(int,void*,size_t,int);
static void notify_user(const char *message) {
    struct { unsigned char header[45]; char text[3075]; } request={0};
    snprintf(request.text,sizeof request.text,"%s",message);
    (void)sceKernelSendNotificationRequest(0,&request,sizeof request,0);
}
#define DATA "/data"
#else
#define notify_user(msg) ((void)0)
#endif
#define ROOT DATA "/homebrew"
#define APP ROOT "/PPSA98510"
#define STAGE ROOT "/.swan-stage"
#ifndef RESTORE
struct Asset { const char *path; const unsigned char *start, *end; };
#include "manifest.h"
#endif
static int absent(const char *name) {
    struct stat s;
    return lstat(name,&s)<0 && errno==ENOENT;
}
#ifndef RESTORE
static int place(const struct Asset *asset) {
    int fd=open(asset->path,O_WRONLY|O_CREAT|O_EXCL|O_NOFOLLOW,0600);
    if(fd<0)return -1;
    FILE *f=fdopen(fd,"wb");
    if(!f)close(fd);
    if(!f) return -1;
    size_t len=(uintptr_t)asset->end-(uintptr_t)asset->start;
    size_t done=fwrite(asset->start,1,len,f);
    if(fclose(f) || done!=len) return -1;
    f=fopen(asset->path,"rb");
    if(!f) return -1;
    unsigned char buf[8192];
    size_t pos=0;
    while(pos<len) {
        size_t n=len-pos;
        if(n>sizeof buf) n=sizeof buf;
        if(fread(buf,1,n,f)!=n || memcmp(buf,asset->start+pos,n)) break;
        pos+=n;
    }
    int ok=pos==len && fgetc(f)==EOF && !ferror(f);
    fclose(f);
    if(!ok) return -1;
    return chmod(asset->path,0755);
}
#endif
#define BASE DATA "/SwanStation-NASBridge"
#define BACK BASE "/backup"
#define HOLD BASE "/.swap"
static int isdir(const char *path) {
    struct stat st;
    return !lstat(path,&st) && S_ISDIR(st.st_mode);
}
static int regular(const char *path) {
    struct stat st;
    return !lstat(path,&st) && S_ISREG(st.st_mode) && st.st_size>0;
}
#define VALID(dir) (isdir(dir) && regular(dir "/eboot.bin") && isdir(dir "/sce_sys") && regular(dir "/sce_sys/param.json"))
#define LOG BASE "/logs/install.txt"
static int result(int code,const char *msg) {
#ifdef RESTORE
    const char *op="restore";
#else
    const char *op="install";
#endif
    char line[320];
    int n=snprintf(line,sizeof line,"SwanStation NASBridge 1.0.0 %s [%d] %s\n",op,code,msg);
    fputs(line,stdout);
    notify_user(line);
    if(!isdir(BASE)||!isdir(BASE "/logs"))return code;
    int fd=open(LOG,O_WRONLY|O_APPEND|O_CREAT|O_NOFOLLOW|O_NONBLOCK,0600);
    if(fd>=0){
        struct stat st;
        if(n>0 && (size_t)n<sizeof line && !fstat(fd,&st) && S_ISREG(st.st_mode) && st.st_nlink==1)
            (void)write(fd,line,(size_t)n);
        close(fd);
    }
    return code;
}

static int ensure(const char *path,mode_t mode){
    if(isdir(path))return 0;
    if(!absent(path)||mkdir(path,mode))return -1;
    return chmod(path,mode);
}
#define USERDATA DATA "/SwanStationPS5"
int main(void){
    if(!isdir(DATA)||ensure(ROOT,0755)||ensure(BASE,0700)||ensure(BASE "/logs",0700))
        return result(1,"Cannot prepare installer paths");
    int active=!absent(APP);
    if(active&&!VALID(APP))return result(2,"Existing app incomplete. Check PPSA98510");
    if(!absent(HOLD))return result(3,"Recovery needed. Preserve .swap and backup");
#ifdef RESTORE
    if(!VALID(BACK))return result(4,"No valid previous app backup");
    if(active && !regular(APP "/.swan-100-rc3"))return result(5,"Unrecognized active app. Restore manually");
    if(active && rename(APP,HOLD))return result(6,"Cannot move active app");
    if(!absent(APP)||rename(BACK,APP)){
        if(active && absent(APP) && !rename(HOLD,APP))return result(7,"Restore failed. Current app reinstated");
        return result(8,"Restore failed. Preserve backup and .swap");
    }
    if(active && rename(HOLD,BACK))return result(9,"Restored. Newer app retained in .swap");
    return result(0,"Previous application restored");
#else
    notify_user("Installing SwanStationPS5-NASBridge v1.0.0...");
    if(active && regular(APP "/.swan-100-rc3"))return result(10,"This installer version is already installed");
    if(!absent(BACK))return result(11,"Move the existing backup to safety before installing");
    if(mkdir(STAGE,0755))return result(12,"Check .swan-stage. Existing app unchanged");
    const char *why="Cannot prepare staging directory";
    size_t made=0,written=0;
    if(chmod(STAGE,0755))goto fail;
    for(;made<sizeof dirs/sizeof dirs[0];made++){
        if(mkdir(dirs[made],0755)||chmod(dirs[made],0755))goto fail;
    }
    for(;written<sizeof files/sizeof files[0];){
        const struct Asset *a=&files[written++];
        if(place(a)){why="App write or verification failed";goto fail;}
    }
    if(!VALID(STAGE)){why="Invalid staged app";goto fail;}
    const char *data[]={USERDATA, USERDATA "/games", USERDATA "/bios", USERDATA "/saves",
        USERDATA "/states", USERDATA "/cheats", USERDATA "/logs", USERDATA "/covers",
        USERDATA "/covers/default",USERDATA "/covers/custom",USERDATA "/covers/3d",NULL};
    for(int i=0;data[i];i++){
        if(ensure(data[i],0777)){why="Cannot prepare SwanStationPS5 data folders";goto fail;}
    }
    if(active&&(!absent(BACK)||rename(APP,BACK))){why="Cannot back up existing app";goto fail;}
    if(!absent(APP)||rename(STAGE,APP)){
        why="Activation failed";
        if(active)why=absent(APP)&&!rename(BACK,APP)?"Previous app reinstated":"Preserve backup for recovery";
        goto fail;
    }
    return result(0,active?"Upgrade complete. Previous app backed up":"Fresh install complete");
fail:
    while(written)unlink(files[--written].path);
    while(made)rmdir(dirs[--made]);
    rmdir(STAGE);
    return result(13,why);
#endif
}
