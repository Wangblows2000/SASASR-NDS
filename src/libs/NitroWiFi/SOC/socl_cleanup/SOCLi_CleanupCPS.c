/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 CPS_Cleanup();
s32 CPS_SetScavengerCallback();
s32 CPS_SetAddressCheckCallback();
s32 WCM_SetRecvDCFCallback();

void SOCLi_CleanupCPS(void) {
    CPS_Cleanup();
    CPS_SetScavengerCallback(0);
    CPS_SetAddressCheckCallback(0);
    WCM_SetRecvDCFCallback(0);
}

#pragma thumb reset
