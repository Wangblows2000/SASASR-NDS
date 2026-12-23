#include <nitro/types.h>

#pragma thumb on

u32 DWCi_AC_GetState(void);
s32 DWCi_AC_GetErrorCode(void);

s32 DWC_AC_GetStatus(void) {
    u32 st = DWCi_AC_GetState();
    if (st <= 1) {
        return 0;
    }
    if (st < 7) {
        return 1;
    }
    if (st == 9) {
        return 4;
    }
    if (st < 10) {
        return 2;
    }
    if (st == 11) {
        return 4;
    }
    if (st < 0x10) {
        return 3;
    }
    if (st == 0x10) {
        return 5;
    }
    if (st == 0x11) {
        return 4;
    }
    return DWCi_AC_GetErrorCode();
}

#pragma thumb reset
