#include <nitro/types.h>

#pragma thumb on

extern u32 SOCLiConfigPtr;
s32 SOCL_CalmDown(void);
s32 SOC_Cleanup(void);

BOOL DWCi_AC_CleanupSoc(void) {
    s32 r;
    if (SOCLiConfigPtr == 0) {
        return TRUE;
    }
    if (SOCL_CalmDown() != 0) {
        return FALSE;
    }
    r = SOC_Cleanup();
    if (r == 0 || r == -0x27) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
