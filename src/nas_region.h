// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <string.h>
#include <strings.h>

static inline int nb_region_tag(const char *s)
{
    for (const char *p=s; *p; ++p) {
        if (*p!='(' && *p!='[') continue;
        const char *q=p+1;
        size_t n=strcspn(q, ")]");
        if (!q[n]) break;
        if ((n==3 && !strncasecmp(q,"USA",3)) || (n==2 && !strncasecmp(q,"US",2))) return 1;
        if ((n==6 && !strncasecmp(q,"Europe",6)) || (n==2 && !strncasecmp(q,"EU",2))) return 2;
        if ((n==5 && !strncasecmp(q,"Japan",5)) || (n==2 && !strncasecmp(q,"JP",2))) return 3;
    }
    return 0;
}

// Shelf and raw CHD report use the same path evidence. Explicit file tags win.
static inline int nb_region(const char *folder, const char *file)
{
    const char *base=strrchr(file,'/');
    int tag=nb_region_tag(base ? base+1 : file);
    if (tag) return tag;
    const char *last=strrchr(folder,'/');
    const char *dir=last ? last+1 : folder;
    tag=nb_region_tag(dir);
    if (tag) return tag;
    if (!strcasecmp(dir,"USA") || !strcasecmp(dir,"US")) return 1;
    if (!strcasecmp(dir,"Europe") || !strcasecmp(dir,"EU")) return 2;
    if (!strcasecmp(dir,"Japan") || !strcasecmp(dir,"JP")) return 3;
    // This library keeps untagged US discs directly at the PSX share root.
    if (!strncmp(folder,"/nfs/smb/",9) && !strcasecmp(dir,"PSX") &&
        last && strchr(folder+9,'/')==last) return 1;
    return 0;
}
