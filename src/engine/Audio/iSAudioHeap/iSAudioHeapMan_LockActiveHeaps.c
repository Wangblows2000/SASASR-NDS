#include <nitro/types.h>
#include "w16/res.h"

#pragma thumb on

static inline BOOL Busy_0205653c(UnkRes_w16 *r) {
    if (r->loaded == 0) {
        r->loaded = 1;
        return FALSE;
    }
    return TRUE;
}

BOOL iSAudioHeapMan_LockActiveHeaps(void) {
    BOOL a = Busy_0205653c(gAudioHeapMan.f14);
    BOOL b = Busy_0205653c(gAudioHeapMan.f4);
    if (a || b) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
