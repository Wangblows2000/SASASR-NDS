#include <nitro/types.h>
#include "w16/res.h"

#pragma thumb on

BOOL iSAudioHeapMan_SetActiveDataHeapById(s32 hash) {
    u32 i;
    UnkResMgr_w16 *m = &gAudioHeapMan;
    u32 n = m->count;
    for (i = 0; i < n; i++) {
        UnkRes_w16 *r = m->items[i];
        if (hash == r->hash) {
            gAudioHeapMan.f14 = r;
            return FALSE;
        }
    }
    gAudioHeapMan.f14 = NULL;
    return TRUE;
}

#pragma thumb reset
