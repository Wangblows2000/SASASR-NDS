#include <nitro/types.h>

#pragma thumb on

BOOL MBi_IsCommSizeValid(u32 a, u32 b, u32 c) {
    if (a > 0x1fe || a < 0xe4) {
        return FALSE;
    }
    if (b > 0x10 || b < 8) {
        return FALSE;
    }
    if ((s32)((a + 0x26) * 4 + 0x14a + ((b + 0x20) * 4 + 0x70) * c) < 0x15e0) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
