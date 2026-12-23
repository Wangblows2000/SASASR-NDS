// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss_wlan.h"
#include "libs/DWC/aoss/aoss_wcm.h"
#include "libs/NitroSDK/os/os_message.h"
#include "libs/NitroSDK/os/os_system.h"

#pragma thumb on

s32 AOSS_Shutdown(void) {
    s32 more = 1;
    s32 ret = -1;
    u32 msg;
    u32 e;
    if ((*(AossDriver *)sAossDriver).free == NULL) {
        return ret;
    }
    if (AOSS_WcmCleanup() == 0) {
        return -1;
    }
    do {
        OS_ReceiveMessage((OSMessageQueue *)sAossMessageQueue, (void **)&msg, 1);
        switch (msg) {
        case 4:
        case 5:
            break;
        case 20:
            more = 0;
            ret = 0;
            (*(AossDriver *)sAossDriver).free((*(AossDriver *)sAossDriver).workBuffer);
            break;
        case 0: case 1: case 2: case 3:
        case 6: case 7: case 8: case 9: case 10: case 11: case 12:
        case 13: case 14: case 15: case 16: case 17: case 18: case 19:
        default:
            more = 0;
            break;
        }
    } while (more != 0);
    e = OS_DisableInterrupts();
    (*(AossDriver *)sAossDriver).alloc = 0;
    (*(AossDriver *)sAossDriver).free = NULL;
    OS_RestoreInterrupts(e);
    return ret;
}

#pragma thumb reset
