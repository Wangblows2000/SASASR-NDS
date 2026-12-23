#include <nitro/types.h>
#include "libs/NitroWiFi/WCM/wcm_system.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void WCM_Init(s32 p0, s32 p1) {
    WCMi_Init((W39Ctx *)p0, p1, 1);
}

#pragma thumb reset
