#include <nitro/types.h>
#include "libs/DWC/ac/ac_cleanup.h"
#include "libs/DWC/ac/ac_main.h"
#include "libs/DWC/auth/dwc_netcheck.h"
#include "libs/NitroWiFi/SOC/soc.h"
#include "libs/NitroWiFi/SOC/socl_cleanup.h"
#include "libs/NitroWiFi/SOC/socl_create.h"
#include "libs/NitroWiFi/WCM/wcm_system.h"

#pragma thumb on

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

BOOL DWCi_AC_CleanupSoc(void) {
    s32 r;
    if (SOCLiConfigPtr == 0) {
        return TRUE;
    }
    if (SOCL_CalmDown() != 0) {
        return FALSE;
    }
    r = ((s32 (*)(void))SOC_Cleanup)();
    if (r == 0 || r == -0x27) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset

