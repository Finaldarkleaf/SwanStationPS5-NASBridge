// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* One scanner at a time. The frontend joins it before launching an SMB game. */
typedef struct SmbSet {
    struct SmbSet *next;
    int count;
    char paths[][SwanStationPS5_PATH_MAX];
} SmbSet;
static SmbSet *smb_sets;

static void smb_clear_sets(void)
{
    while (smb_sets) {
        SmbSet *old = smb_sets;
        smb_sets = old->next;
        free(old);
    }
}

static void smb_register_set(const char *dir, NameBuf *names, int n)
{
    if (n<2 || n>MAX_DIR_FILES || strncmp(dir,"/nfs/smb/",9)) return;
    SmbSet *set = malloc(sizeof(*set) + (size_t)n * sizeof(set->paths[0]));
    if (!set) return;
    set->count=n;
    for (int i=0; i<n; ++i) {
        if (!names[i][0] || strpbrk(names[i],"/\\\r\n") || strpbrk(dir,"\r\n")) { free(set); return; }
        int len=snprintf(set->paths[i],sizeof(set->paths[i]),"%s/%s",dir,names[i]);
        if (len<0 || len >= (int)sizeof(set->paths[i])) { free(set); return; }
    }
    set->next=smb_sets;
    smb_sets=set;
}

int library_smb_playlist(const char *first, const char *cache, char *out, size_t size)
{
    for (SmbSet *set=smb_sets; set; set=set->next) {
        if (strcmp(first,set->paths[0])) continue;
        unsigned long long hash=14695981039346656037ULL;
        for (const unsigned char *p=(const unsigned char *)first; *p; ++p)
            hash=(hash ^ *p)*1099511628211ULL;
        int len=snprintf(out,size,"%s/nb-%016llx.m3u",cache,hash);
        if (len<0 || (size_t)len>=size) return 0;
        FILE *f=fopen(out,"wb");
        if (!f) return 0;
        int ok=1;
        for(int i=0;i<set->count;++i)
            if (fprintf(f,"%s\n",set->paths[i])<0) ok=0;
        if (fclose(f) || !ok) return 0;
        return set->count;
    }
    return 0;
}
