// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x10];
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1c;
    u32 f20;
    u32 f24;
    u8 pad28[0x34];
    u8 *f5c;
} UnkStruct_0211ecf0;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
} UnkStruct_0210d514;

typedef struct {
    u8 data[0x2c];
} UnkStruct_02079238_alarm;

extern UnkStruct_0211ecf0 sRakuRaku;
extern UnkStruct_0210d514 sRakuRakuConfig;
extern u8 sRakuRakuSocketConfig[];

void OS_CreateAlarm(void *alarm);
void OS_SetAlarm(void *alarm, u64 tick, void (*handler)(void *), void *arg);
void OS_CancelAlarm(void *alarm);
void OS_Sleep(u32 ms);
s32 RakuRaku_WcmConnect(u8 *buf, s32 a, u32 size);
u32 RakuRaku_GetTimeMs(void);
s32 RakuRaku_PopMessage(void);
s32 SOC_Startup(void *p);
void RakuRaku_OnAlarm(void *arg);

s32 RakuRaku_ConnectToAp(void) {
    UnkStruct_02079238_alarm alarm;
    s32 run = 1;
    s32 ret = -2;
    u8 *buf;
    s32 msg;

    buf = sRakuRaku.f5c + sRakuRaku.f18 * 0xc0;
    if (buf == NULL) {
        return 0;
    }
    if (RakuRaku_WcmConnect(buf, 0, 0x30000) == 0) {
        return -2;
    }
    OS_CreateAlarm(&alarm);
    OS_SetAlarm(&alarm, 0x3fec42, RakuRaku_OnAlarm, (void *)0x12);
    do {
        if (RakuRaku_GetTimeMs() >= sRakuRakuConfig.fc) {
            ret = -3;
            break;
        }
        if (sRakuRaku.f10 != 0) {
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
                if (sRakuRaku.f10 != 0) {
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
    OS_CancelAlarm(&alarm);
    while (RakuRaku_PopMessage() != 0) {
    }
    if (ret > 0) {
        sRakuRaku.f20 = 1;
        if (SOC_Startup(sRakuRakuSocketConfig) < 0) {
            ret = -2;
        } else {
            sRakuRaku.f24 = 1;
        }
    }
    return ret;
}

#pragma thumb reset
