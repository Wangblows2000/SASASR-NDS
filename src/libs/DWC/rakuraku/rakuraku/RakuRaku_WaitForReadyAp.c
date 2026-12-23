// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on
#pragma opt_dead_assignments off

typedef struct {
    u8 pad0[0xc];
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
    u8 pad1c[0x38 - 0x1c];
    s32 f38;
    u8 pad3c[0x5c - 0x3c];
    u8 *f5c;
    u8 pad60[0x70 - 0x60];
    s32 f70;
} UnkStruct_0207958c_g;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
} UnkStruct_0207958c_cfg;

typedef struct {
    u8 data[0x2c];
} UnkStruct_0207958c_alarm;

typedef struct {
    u8 data[0x20];
} UnkStruct_0207958c_tmp;

typedef struct {
    u32 len;
    u8 ssid[0x24];
    u8 bssid[6];
    u16 flag;
} UnkStruct_0207958c_ent;

typedef struct {
    s32 n;
    UnkStruct_0207958c_ent e[1];
} UnkStruct_0207958c_list;

extern UnkStruct_0207958c_g sRakuRaku;
extern UnkStruct_0207958c_cfg sRakuRakuConfig;
extern u8 sRakuRakuApSsid[];
extern u8 sRakuRakuApBssid[];

void *RakuRaku_Calloc(u32 a, u32 size);
void RakuRaku_Free(void *p);
u32 RakuRaku_GetTimeMs(void);
s32 RakuRaku_WcmSearch(u32 a, u32 b, u32 c, u32 d);
void OS_CreateAlarm(void *alarm);
void OS_SetAlarm(void *alarm, u64 tick, void (*handler)(void *), void *arg);
void OS_CancelAlarm(void *alarm);
void OS_Sleep(u32 ms);
s32 RakuRaku_PopMessage(void);
s32 RakuRaku_WcmCopyApList(u8 *bss, s32 n);
void *memcpy(void *dst, const void *src, u32 n);
BOOL RakuRaku_FindReadyAp(UnkStruct_0207958c_list *a, UnkStruct_0207958c_list *b, s32 *idx);
void strcpy(u8 *dst, const u8 *src);
void RakuRaku_MacToString(UnkStruct_0207958c_tmp *t);
void RakuRaku_NotifyStatus(void);
void RakuRaku_OnAlarm(void *arg);

s32 RakuRaku_WaitForReadyAp(void) {
    UnkStruct_0207958c_tmp tmp;
    UnkStruct_0207958c_alarm alarm;
    s32 idx;
    s32 i;
    s32 k;
    s32 j;
    u32 size;
    UnkStruct_0207958c_list *cur;
    UnkStruct_0207958c_list *prev;
    s32 ret;
    s32 run;
    s32 best;
    s32 msg;

    ret = -1;
    idx = 0;
    prev = NULL;
    size = sRakuRaku.f70 * 0x30 + 0x34;
    cur = (UnkStruct_0207958c_list *)RakuRaku_Calloc(1, size);
    if (cur == NULL || (prev = (UnkStruct_0207958c_list *)RakuRaku_Calloc(1, size)) == NULL) {
        goto end;
    }
    for (i = 0; i < 30 && sRakuRaku.f10 == 0; i++) {
        if (RakuRaku_GetTimeMs() >= sRakuRakuConfig.fc) {
            break;
        }
        if (RakuRaku_WcmSearch(0, 0, 0, 0x30bffe) == 0) {
            ret = -2;
            goto end;
        }
        OS_CreateAlarm(&alarm);
        OS_SetAlarm(&alarm, 0xffb10, RakuRaku_OnAlarm, (void *)0x13);
        run = 1;
        best = 0;
        do {
            OS_Sleep(10);
            if (RakuRaku_GetTimeMs() >= sRakuRakuConfig.fc) {
                break;
            }
            if (sRakuRaku.f10 != 0) {
                break;
            }
            while ((msg = RakuRaku_PopMessage()) != 0) {
                switch (msg) {
                case 19:
                    run = 0;
                    break;
                case 5: {
                    s32 n = RakuRaku_WcmCopyApList(sRakuRaku.f5c, sRakuRaku.f70);
                    if (n > best) {
                        best = n;
                        OS_CancelAlarm(&alarm);
                        OS_SetAlarm(&alarm, 0xffb10, RakuRaku_OnAlarm, (void *)0x13);
                    }
                    break;
                }
                case 10:
                    run = 0;
                    break;
                case 4:
                case 8:
                case 18:
                    break;
                case 1:
                case 2:
                case 3:
                case 6:
                case 7:
                case 9:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                case 16:
                case 17:
                default:
                    run = 0;
                    break;
                }
            }
        } while (run);
        OS_CancelAlarm(&alarm);
        while (RakuRaku_PopMessage() != 0) {
        }
        if (sRakuRaku.f10 != 0) {
            break;
        }
        j = 0;
        if (best >= sRakuRaku.f70) {
            ret = -6;
            goto end;
        }
        {
            u8 *bss = sRakuRaku.f5c;
            k = 0;
            if (best > 0) {
                for (; k < best; k++) {
                    memcpy(cur->e[j].ssid, bss + 0xc, 0x20);
                    cur->e[j].len = *(u16 *)(bss + 0xa);
                    cur->e[j].ssid[*(u16 *)(bss + 0xa)] = 0;
                    cur->e[j].flag = (*(u16 *)(bss + 0x2c) & 0x10) ? 1 : 0;
                    {
                        u8 *d = cur->e[j].bssid;
                        d[0] = bss[4];
                        d[1] = bss[5];
                        d[2] = bss[6];
                        d[3] = bss[7];
                        d[4] = bss[8];
                        d[5] = bss[9];
                    }
                    bss += 0xc0;
                    j++;
                }
            }
        }
        cur->n = best;
        if (sRakuRaku.f38 != 1 && RakuRaku_FindReadyAp(cur, prev, &idx)) {
            UnkStruct_0207958c_ent *e = &cur->e[idx];
            u8 *b;
            sRakuRaku.f18 = idx;
            strcpy(sRakuRakuApSsid, e->ssid);
            b = e->bssid;
            sRakuRakuApBssid[0] = b[0];
            sRakuRakuApBssid[1] = b[1];
            sRakuRakuApBssid[2] = b[2];
            sRakuRakuApBssid[3] = b[3];
            sRakuRakuApBssid[4] = b[4];
            sRakuRakuApBssid[5] = b[5];
            RakuRaku_MacToString(&tmp);
            break;
        }
        memcpy(prev, cur, size);
        sRakuRaku.f38 = 2;
        RakuRaku_NotifyStatus();
    }
    if (i >= 30 || RakuRaku_GetTimeMs() > sRakuRakuConfig.fc) {
        ret = -3;
    } else if (sRakuRaku.f10 != 0) {
        ret = -8;
    } else {
        ret = 1;
    }
end:
    if (cur != NULL) {
        RakuRaku_Free(cur);
    }
    if (prev != NULL) {
        RakuRaku_Free(prev);
    }
    return ret;
}

#pragma thumb reset
