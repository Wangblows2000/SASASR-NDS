// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss_wlan.h"
#include "libs/NitroSDK/os/os_message.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void AOSS_OnWcmMessage(s32 p0) {
    OS_SendMessage((OSMessageQueue *)sAossMessageQueue, (void *)p0, 0);
}

#pragma thumb reset
