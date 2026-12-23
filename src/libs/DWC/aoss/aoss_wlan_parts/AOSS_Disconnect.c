// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss_wlan.h"
#include "libs/DWC/aoss/aoss_wcm.h"
#include "libs/NitroSDK/os/os_message.h"

#pragma thumb on

s32 AOSS_Disconnect(void) {
    s32 ret = -1;
    s32 more;
    u32 msg;
    if (AOSS_WcmDisconnect()) {
        do {
            OS_ReceiveMessage((OSMessageQueue *)sAossMessageQueue, (void **)&msg, 1);
            if (msg == 14) {
                more = 0;
                ret = 0;
            } else {
                more = 0;
            }
        } while (more != 0);
    }
    return ret;
}

#pragma thumb reset
