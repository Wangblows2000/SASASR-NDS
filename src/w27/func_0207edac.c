#include <nitro/types.h>
#include <w27/w27.h>

#pragma thumb on

BOOL func_0207edac(s32 a, u32 b) {
    data_0212028c.f0 = a;
    data_0212028c.f8.w = b;
    if (a < 0 || a > 6) {
        return FALSE;
    }
    if (data_0212028c.f8.b.lo > 1) {
        return FALSE;
    }
    if (data_0212028c.f8.b.hi & 2) {
        return FALSE;
    }
    if (a != 0 && (data_0212028c.f8.b.hi & 1)) {
        return FALSE;
    }
    if (a == 0 && !(data_0212028c.f8.b.hi & 1)) {
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
