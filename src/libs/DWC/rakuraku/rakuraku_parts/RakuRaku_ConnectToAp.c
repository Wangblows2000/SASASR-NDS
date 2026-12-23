// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/NitroSDK/os/os_alarm.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroSDK/os/os_valarm.h"
#include "libs/NitroWiFi/SOC/soc.h"

typedef struct UnkStruct_0210d514_RakuRaku_ConnectToAp UnkStruct_0210d514_RakuRaku_ConnectToAp;
typedef struct UnkStruct_0211ecf0_RakuRaku_ConnectToAp UnkStruct_0211ecf0_RakuRaku_ConnectToAp;

struct UnkStruct_0211ecf0_RakuRaku_ConnectToAp {
    u8 pad0[0x10];
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1c;
    u32 f20;
    u32 f24;
    u8 pad28[0x34];
    u8 *f5c;
};

struct UnkStruct_0210d514_RakuRaku_ConnectToAp {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
};

#pragma thumb on

s32 RakuRaku_ConnectToAp(void) {
    OSiAlarm alarm;
    s32 run = 1;
    s32 ret = -2;
    u8 *buf;
    s32 msg;

    buf = (*(UnkStruct_0211ecf0_RakuRaku_ConnectToAp *)&sRakuRaku).f5c + (*(UnkStruct_0211ecf0_RakuRaku_ConnectToAp *)&sRakuRaku).f18 * 0xc0;
    if (buf == NULL) {
        return 0;
    }
    if (RakuRaku_WcmConnect(buf, 0, 0x30000) == 0) {
        return -2;
    }
    OS_CreateAlarm((u8 *)&alarm);
    OS_SetAlarm(&alarm, 0x3fec42, ((void (*)(void *))RakuRaku_OnAlarm), (void *)0x12);
    do {
        if (((u32 (*)(void))RakuRaku_GetTimeMs)() >= (*(UnkStruct_0210d514_RakuRaku_ConnectToAp *)&sRakuRakuConfig).fc) {
            ret = -3;
            break;
        }
        if ((*(UnkStruct_0211ecf0_RakuRaku_ConnectToAp *)&sRakuRaku).f10 != 0) {
            ret = -8;
            break;
        }
        OS_Sleep(10);
        while ((msg = RakuRaku_PopMessage()) != 0) {
            switch (msg) {
            case 12:
                run = 0;
                ret = 1;
                break;
            case 13:
                if ((*(UnkStruct_0211ecf0_RakuRaku_ConnectToAp *)&sRakuRaku).f10 != 0) {
                    run = 0;
                    ret = -8;
                } else if (RakuRaku_WcmConnect(buf, 0, 0x30000) == 0) {
                    return ret;
                }
                break;
            case 4:
            case 5:
            case 18:
            case 19:
                break;
            default:
                run = 0;
                break;
            }
        }
    } while (run != 0);
    OS_CancelAlarm((u8 *)&alarm);
    while (RakuRaku_PopMessage() != 0) {
    }
    if (ret > 0) {
        (*(UnkStruct_0211ecf0_RakuRaku_ConnectToAp *)&sRakuRaku).f20 = 1;
        if (((s32 (*)(void *))SOC_Startup)(sRakuRakuSocketConfig) < 0) {
            ret = -2;
        } else {
            (*(UnkStruct_0211ecf0_RakuRaku_ConnectToAp *)&sRakuRaku).f24 = 1;
        }
    }
    return ret;
}

#pragma thumb reset
