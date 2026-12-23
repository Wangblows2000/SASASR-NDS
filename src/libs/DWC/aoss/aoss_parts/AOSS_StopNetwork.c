#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"
#include "libs/DWC/aoss/aoss_wlan.h"
#include "libs/NitroWiFi/SOC/soc.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

s32 AOSS_StopNetwork(void) {
    s32 t0 = ((s32 (*)())SOC_Cleanup)();
    if (t0 < 0) {
        return -1;
    }
    s32 t1 = ((s32 (*)())AOSS_Disconnect)(t0);
    s32 v2 = t1;
    if (t1 != 0) {
        v2 = 1;
    } else {
        v2 = 0;
    }
    return -v2;
}

#pragma thumb reset
