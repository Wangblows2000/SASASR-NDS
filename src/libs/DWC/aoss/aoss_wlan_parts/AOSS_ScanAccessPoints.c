// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss_wlan.h"
#include "libs/DWC/ac/ac_callback.h"
#include "libs/DWC/aoss/aoss_wcm.h"
#include "libs/NitroSDK/os/os_alarm.h"
#include "libs/NitroSDK/os/os_message.h"
#include "libs/NitroSDK/os/os_valarm.h"

#pragma thumb on

s32 AOSS_ScanAccessPoints(UnkStruct_0207800c **out) {
    OSiAlarm alarm;
    u32 msg;
    s32 ret = -1;
    s32 more = 1;
    u8 *work;
    u8 *buf;
    s32 started = 0;
    s32 count = 0;
    s32 wait = 0;
    UnkStruct_0207800c *p;
    s32 i;

    if ((*(AossDriver *)sAossDriver).alloc == NULL || (*(AossDriver *)sAossDriver).free == NULL) {
        return -1;
    }
    buf = (*(AossDriver *)sAossDriver).alloc(0x3000);
    if (buf == NULL) {
        return -1;
    }
    work = buf;
    if (AOSS_WcmSearch(0, 0, 0, 0x30bffe) == 0) {
        goto end;
    }
    OS_CreateAlarm((u8 *)&alarm);
    OS_SetAlarm(&alarm, 0x3fec42, ((void (*)(void *))AOSS_OnAlarm), (void *)0x13);
    do {
        OS_ReceiveMessage((OSMessageQueue *)sAossMessageQueue, (void **)&msg, 1);
        switch (msg) {
        case 4:
        case 8:
        case 18:
            break;
        case 19:
            if (started == 0) {
                if (wait != 0) {
                    count = AOSS_WcmCopyApList(buf, 0x40);
                }
                if (AOSS_WcmEndSearch() == 0) {
                    goto cleanup;
                }
                started = 1;
            }
            break;
        case 5:
            if (started == 0) {
                if (wait < 8) {
                    wait++;
                } else {
                    count = AOSS_WcmCopyApList(buf, 0x40);
                    if (AOSS_WcmEndSearch() == 0) {
                        goto cleanup;
                    }
                    started = 1;
                }
            }
            break;
        case 10:
            more = 0;
            ret = 0;
            break;
        case 0: case 1: case 2: case 3: case 6: case 7: case 9:
        case 11: case 12: case 13: case 14: case 15: case 16: case 17:
        default:
            goto cleanup;
        }
    } while (more != 0);
    if (count != 0) {
        p = (*(AossDriver *)sAossDriver).alloc(sizeof(UnkStruct_0207800c) + (count - 1) * sizeof(AossApEntry));
        if (p == NULL) {
            goto cleanup;
        }
    } else {
        p = (*(AossDriver *)sAossDriver).alloc(sizeof(UnkStruct_0207800c));
        if (p == NULL) {
            goto cleanup;
        }
    }
    *out = p;
    p->count = count;
    for (i = 0; i < count; i++) {
        AOSS_ConvertBssDesc((WMBssDesc *)buf, &p->ent[i]);
        buf += 0xc0;
    }
cleanup:
    OS_CancelAlarm((u8 *)&alarm);
    while (OS_ReceiveMessage((OSMessageQueue *)sAossMessageQueue, (void **)&msg, 0) == 1) {
    }
end:
    (*(AossDriver *)sAossDriver).free(work);
    return ret;
}

#pragma thumb reset
