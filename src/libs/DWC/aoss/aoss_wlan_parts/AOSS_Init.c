// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss_wlan.h"
#include "libs/DWC/aoss/aoss_wcm.h"
#include "libs/NitroSDK/os/os_message.h"
#include "libs/NitroSDK/os/os_system.h"

#pragma thumb on

s32 AOSS_Init(void *(*alloc)(u32 size), void (*freefn)(void *p)) {
    s32 more = 1;
    u32 msg;
    u32 e;
    OS_InitMessageQueue(sAossMessageQueue, (s32)sAossMessages, 4);
    if (alloc == NULL || freefn == NULL) {
        return -1;
    }
    e = OS_DisableInterrupts();
    (*(AossDriver *)sAossDriver).alloc = alloc;
    (*(AossDriver *)sAossDriver).free = freefn;
    OS_RestoreInterrupts(e);
    (*(AossDriver *)sAossDriver).workBuffer = (*(AossDriver *)sAossDriver).alloc(0x5890);
    if ((*(AossDriver *)sAossDriver).workBuffer == NULL) {
        return -1;
    }
    if (AOSS_WcmStartup(((void (*)(void))AOSS_OnWcmMessage), (*(AossDriver *)sAossDriver).workBuffer, 0x5890) == 0) {
        more = 0;
    }
    while (more != 0) {
        OS_ReceiveMessage((OSMessageQueue *)sAossMessageQueue, (void **)&msg, 1);
        switch (msg) {
        case 4:
        case 5:
            break;
        case 6:
            return 0;
        case 0: case 1: case 2: case 3:
        case 7: case 8: case 9: case 10: case 11: case 12:
        case 13: case 14: case 15:
        default:
            more = 0;
            break;
        }
    }
    (*(AossDriver *)sAossDriver).free((*(AossDriver *)sAossDriver).workBuffer);
    return -1;
}

#pragma thumb reset
