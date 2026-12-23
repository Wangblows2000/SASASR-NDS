#include <nitro/types.h>

#pragma thumb on

s32 WCM_GetPhase(void);
void WCM_Finish(void);
void WCM_CleanupAsync(void);
void WCM_EndSearchAsync(void);
void WCM_DisconnectAsync(void);
void WCM_TerminateAsync(void);
void DWCi_AC_SetError(s32 a);

s32 DWCi_AC_CleanupWcm(void) {
    s32 r;
    switch (WCM_GetPhase()) {
    case 0:
        return 1;
    case 1:
        WCM_Finish();
        break;
    case 3:
        WCM_CleanupAsync();
        break;
    case 6:
        WCM_EndSearchAsync();
        break;
    case 9:
        WCM_DisconnectAsync();
        break;
    case 12:
        WCM_TerminateAsync();
        break;
    case 11:
        r = 0;
        DWCi_AC_SetError(r);
        return r - 1;
    }
    return 0;
}

#pragma thumb reset
