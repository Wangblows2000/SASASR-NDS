// cc: 2.0/sp2p3
// flags: -O2,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99
// bss: 0x0211eb80-0x0211ec40
#include <nitro/types.h>

#pragma thumb on
#pragma opt_propagation off
#pragma opt_dead_assignments off

typedef struct {
    u32 len;
    u8 ssid[0x20];
    u32 f24;
    u32 keylen;
    u8 key[0x20];
} UnkStruct_02078184;

typedef struct {
    u8 type;
    u8 idx;
    u8 key[4][0x14];
    u8 rest[0xe];
} UnkStruct_0211ec40;

typedef struct {
    u8 pad[0xa];
    u16 n;
    u8 rest[0xb4];
} UnkStruct_0211eb80;

typedef struct {
    u8 data[0x2c];
} OSAlarm_;

extern UnkStruct_0211ec40 sAossWepDesc;
UnkStruct_0211eb80 sAossBssDesc = {0};
extern u8 sAossMessageQueue[];

void MI_CpuFill8(void *dst, s32 v, u32 n);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
void WCM_ClearApList(void);
BOOL AOSS_WcmSearch(u8 *bssid, u8 *ssid, s32 len, u32 d);
void OS_CreateAlarm(void *alarm);
void OS_SetAlarm(void *alarm, u64 tick, void (*handler)(s32), s32 arg);
void OS_CancelAlarm(void *alarm);
BOOL OS_ReceiveMessage(void *mq, void *msg, s32 flags);
s32 AOSS_WcmCopyApList(void *buf, s32 max);
void AOSS_SetBssDescSsid(void *p0, void *p1);
BOOL AOSS_WcmConnect(const void *cfg, const void *opt, u32 arg);
void AOSS_FillConnection(void *p0, void *p1, s32 p2);
void AOSS_OnAlarm(s32 p0);

s32 AOSS_Connect(UnkStruct_02078184 *p, void *out) {
    OSAlarm_ alarm;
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
        OS_CreateAlarm(&alarm);
        OS_SetAlarm(&alarm, 0x3fec42, AOSS_OnAlarm, 0x12);
        while (loop) {
            OS_ReceiveMessage(sAossMessageQueue, &msg, 1);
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
                    OS_CancelAlarm(&alarm);
                    if (AOSS_WcmCopyApList(&sAossBssDesc, 1) != 1) {
                        loop = FALSE;
                    } else {
                        AOSS_SetBssDescSsid(p, &sAossBssDesc);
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
                AOSS_SetBssDescSsid(p, &sAossBssDesc);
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
        OS_CancelAlarm(&alarm);
        while (OS_ReceiveMessage(sAossMessageQueue, &msg, 0) == 1) {
        }
    }
    AOSS_FillConnection(out, &sAossBssDesc, result == 0 ? 1 : 0);
    return result;
}

#pragma thumb reset
