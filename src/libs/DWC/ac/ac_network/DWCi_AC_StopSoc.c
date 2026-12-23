#include <nitro/types.h>

#pragma thumb on

s32 SOCL_CalmDown(void);
s32 SOC_Cleanup(void);

u32 DWCi_AC_StopSoc(void) {
    s32 r;
    if (SOCL_CalmDown() != 0) {
        return 0xb;
    }
    r = SOC_Cleanup();
    if (r == 0 || r == -0x27) {
        return 9;
    }
    return 0xb;
}

#pragma thumb reset
