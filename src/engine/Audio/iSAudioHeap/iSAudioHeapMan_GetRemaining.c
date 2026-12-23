#include <nitro/types.h>
#include "w16/res.h"

#pragma thumb on

s32 iSAudioHeapMan_GetRemaining(s32 hash) {
    u32 i;
    UnkResMgr_w16 *m = &gAudioHeapMan;
    u32 n = m->count;
    for (i = 0; i < n; i++) {
        UnkRes_w16 *r = m->items[i];
        if (hash == r->hash) {
            return r->f8 - (r->fc - r->f4);
        }
    }
    return 0;
}

#pragma thumb reset
