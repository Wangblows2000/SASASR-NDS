#include <nitro/types.h>
#include "libs/DWC/ac/ac_startup.h"
#include "libs/DWC/ac/ac_callback.h"
#include "libs/DWC/ac/ac_list.h"
#include "libs/DWC/ac/ac_main.h"
#include "libs/NitroWiFi/WCM/wcm_system.h"

/* Object returned by DWCi_AC_GetMemory(1): allocator callbacks + state. */

/* sMemory_ac_main: block pointers, indexed by DWCi_AC_GetMemory mask. */

#pragma thumb on

u32 DWCi_AC_ProcessStartup(void) {
    WCMConfig req;
    s32 m = WCM_GetPhase();
    u8 *o = (u8 *)DWCi_AC_GetMemory(0x10);
    s32 r;
    if (m == 1) {
        req.dmaNo = o[0xd0a];
        req.apListBuf = 0;
        req.apListBufSize = 0;
        req.apListMode = 0;
        DWCi_AC_BuildSearchList(0);
        r = WCM_StartupAsync(&req, DWCi_AC_WcmCallback);
        if (r == 1 || r >= 4) {
            DWCi_AC_SetError(1);
            return 0x11;
        }
    } else {
        return 1;
    }
    return 2;
}

#pragma thumb reset
