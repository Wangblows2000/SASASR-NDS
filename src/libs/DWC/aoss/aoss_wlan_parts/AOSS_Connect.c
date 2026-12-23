// cc: 2.0/sp2p3
// flags: -O2,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99
// bss: 0x0211eb80-0x0211ec40
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss_wlan.h"
#include "libs/DWC/aoss/aoss_wcm.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_alarm.h"
#include "libs/NitroSDK/os/os_message.h"
#include "libs/NitroSDK/os/os_valarm.h"
#include "libs/NitroWiFi/WCM/wcm_aplist.h"

#pragma thumb on
#pragma opt_propagation off
#pragma opt_dead_assignments off

UnkStruct_0211eb80 sAossBssDesc = {0};

s32 AOSS_Connect(UnkStruct_02078184 *p, void *out) {
    OSiAlarm alarm;
    s32 msg;
    s32 result;
    s32 retry;
    BOOL loop;
    BOOL connected;
    u32 mode;
    s32 i;

    loop = TRUE;
    result = -1;
    connected = FALSE;
    if (p->f24 == 0) {
        mode = 0x80000;
    } else if (p->f24 == 1) {
        mode = 0xc0000;
    }
    mode |= 0x30000;
    MI_CpuFill8(&sAossWepDesc, 0, 0x60);
    if (p->keylen == 5) {
        sAossWepDesc.type = 1;
    } else if (p->keylen == 13) {
        sAossWepDesc.type = 2;
    } else if (p->keylen == 16) {
        sAossWepDesc.type = 3;
    } else {
        return -1;
    }
    {
        UnkStruct_0211ec40 *w = &sAossWepDesc;
        w->idx = connected;
        MI_CpuCopy8(p->key, (u8 *)w + (connected * 0x14 + 2), p->keylen);
    }
    WCM_ClearApList();
    if (AOSS_WcmSearch(NULL, p->ssid, p->len, 0x30bffe) != 0) {
        retry = 0;
        OS_CreateAlarm((u8 *)&alarm);
        ((void (*)(void *, u64, void (*)(s32), s32))OS_SetAlarm)(&alarm, 0x3fec42, AOSS_OnAlarm, 0x12);
        while (loop) {
            OS_ReceiveMessage((OSMessageQueue *)sAossMessageQueue, (void **)&msg, 1);
            switch (msg) {
            case 18:
                if (!connected) {
                    loop = FALSE;
                }
                break;
            case 19:
                i = 0;
                break;
            case 4:
            case 8:
                break;
            case 5:
                if (!connected) {
                    OS_CancelAlarm((u8 *)&alarm);
                    if (AOSS_WcmCopyApList((u8 *)&sAossBssDesc, 1) != 1) {
                        loop = FALSE;
                    } else {
                        AOSS_SetBssDescSsid((u8 *)p, (u8 *)&sAossBssDesc);
                        for (i = 0; i < sAossBssDesc.n; i++) {
                        }
                        if (AOSS_WcmConnect(&sAossBssDesc, &sAossWepDesc, mode) == 0) {
                            loop = FALSE;
                        } else {
                            connected = TRUE;
                        }
                    }
                }
                break;
            case 10:
                AOSS_SetBssDescSsid((u8 *)p, (u8 *)&sAossBssDesc);
                if (AOSS_WcmConnect(&sAossBssDesc, &sAossWepDesc, mode) == 0) {
                    loop = FALSE;
                }
                break;
            case 12:
                loop = FALSE;
                result = 0;
                break;
            case 13:
                if (++retry < 3) {
                    if (AOSS_WcmConnect(&sAossBssDesc, &sAossWepDesc, mode) == 0) {
                        loop = FALSE;
                    }
                } else {
                    loop = FALSE;
                }
                break;
            default:
                loop = FALSE;
                break;
            }
        }
        OS_CancelAlarm((u8 *)&alarm);
        while (OS_ReceiveMessage((OSMessageQueue *)sAossMessageQueue, (void **)&msg, 0) == 1) {
        }
    }
    AOSS_FillConnection(out, (s32)&sAossBssDesc, result == 0 ? 1 : 0);
    return result;
}

#pragma thumb reset
