#include <nitro/types.h>
#include <w27/w27.h>

#pragma thumb on

BOOL DWCUtil_SetParams(s32 a, u32 b) {
    gDWCUtil.f0 = a;
    gDWCUtil.f8.w = b;
    if (a < 0 || a > 6) {
        return FALSE;
    }
    if (gDWCUtil.f8.b.lo > 1) {
        return FALSE;
    }
    if (gDWCUtil.f8.b.hi & 2) {
        return FALSE;
    }
    if (a != 0 && (gDWCUtil.f8.b.hi & 1)) {
        return FALSE;
    }
    if (a == 0 && !(gDWCUtil.f8.b.hi & 1)) {
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
