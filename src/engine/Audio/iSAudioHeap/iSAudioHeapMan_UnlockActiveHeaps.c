#include <nitro/types.h>
#include "w16/res.h"

#pragma thumb on

static inline BOOL Busy_02056584(UnkRes_w16 *r) {
    if (r->loaded == 1) {
        r->loaded = 0;
        return FALSE;
    }
    return TRUE;
}

BOOL iSAudioHeapMan_UnlockActiveHeaps(void) {
    BOOL a = Busy_02056584(gAudioHeapMan.f14);
    BOOL b = Busy_02056584(gAudioHeapMan.f4);
    if (a || b) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
