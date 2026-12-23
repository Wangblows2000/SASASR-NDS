#include <nitro/types.h>

#pragma thumb on

s32 DWCi_AC_CleanupWcm(void);
void DWC_Netcheck_Abort(void);
void DWC_Netcheck_Destroy(void);
s32 DWCi_AC_CleanupSoc(void);

BOOL DWCi_AC_CleanupStep(u8 *state) {
    u8 s = *state;
    if (s <= 10) {
        s32 r = DWCi_AC_CleanupWcm();
        if (r == 1) {
            *state = 0;
            return TRUE;
        }
        if (r == -1) {
            *state = 0x12;
            return TRUE;
        }
    } else if (s == 0xe) {
        DWC_Netcheck_Abort();
        DWC_Netcheck_Destroy();
        *state = 0xc;
    } else if (s < 0x12) {
        if (DWCi_AC_CleanupSoc() == 1) {
            *state = 10;
        }
    }
    return FALSE;
}

#pragma thumb reset
