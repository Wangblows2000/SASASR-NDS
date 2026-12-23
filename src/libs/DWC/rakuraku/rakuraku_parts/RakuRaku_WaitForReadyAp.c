// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/GameSpy/common/gsLargeInt.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/string.h"
#include "libs/NitroSDK/os/os_alarm.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroSDK/os/os_valarm.h"

typedef struct UnkStruct_0207958c_cfg UnkStruct_0207958c_cfg;
typedef struct UnkStruct_0207958c_g UnkStruct_0207958c_g;
typedef struct UnkStruct_0207958c_list UnkStruct_0207958c_list;
typedef struct UnkStruct_0207958c_tmp UnkStruct_0207958c_tmp;

struct UnkStruct_0207958c_g {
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
};

struct UnkStruct_0207958c_cfg {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
};

struct UnkStruct_0207958c_tmp {
    u8 data[0x20];
};

struct UnkStruct_0207958c_list {
    s32 n;
    RakuRakuScanEntry e[1];
};

#pragma thumb on
#pragma opt_dead_assignments off

s32 RakuRaku_WaitForReadyAp(void) {
    UnkStruct_0207958c_tmp tmp;
    OSiAlarm alarm;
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
    size = (*(UnkStruct_0207958c_g *)&sRakuRaku).f70 * 0x30 + 0x34;
    cur = (UnkStruct_0207958c_list *)RakuRaku_Calloc(1, size);
    if (cur == NULL || (prev = (UnkStruct_0207958c_list *)RakuRaku_Calloc(1, size)) == NULL) {
        goto end;
    }
    for (i = 0; i < 30 && (*(UnkStruct_0207958c_g *)&sRakuRaku).f10 == 0; i++) {
        if (((u32 (*)(void))RakuRaku_GetTimeMs)() >= (*(UnkStruct_0207958c_cfg *)&sRakuRakuConfig).fc) {
            break;
        }
        if (RakuRaku_WcmSearch(0, 0, 0, 0x30bffe) == 0) {
            ret = -2;
            goto end;
        }
        OS_CreateAlarm((u8 *)&alarm);
        OS_SetAlarm(&alarm, 0xffb10, ((void (*)(void *))RakuRaku_OnAlarm), (void *)0x13);
        run = 1;
        best = 0;
        do {
            OS_Sleep(10);
            if (((u32 (*)(void))RakuRaku_GetTimeMs)() >= (*(UnkStruct_0207958c_cfg *)&sRakuRakuConfig).fc) {
                break;
            }
            if ((*(UnkStruct_0207958c_g *)&sRakuRaku).f10 != 0) {
                break;
            }
            while ((msg = RakuRaku_PopMessage()) != 0) {
                switch (msg) {
                case 19:
                    run = 0;
                    break;
                case 5: {
                    s32 n = RakuRaku_WcmCopyApList((*(UnkStruct_0207958c_g *)&sRakuRaku).f5c, (*(UnkStruct_0207958c_g *)&sRakuRaku).f70);
                    if (n > best) {
                        best = n;
                        OS_CancelAlarm((u8 *)&alarm);
                        OS_SetAlarm(&alarm, 0xffb10, ((void (*)(void *))RakuRaku_OnAlarm), (void *)0x13);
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
        OS_CancelAlarm((u8 *)&alarm);
        while (RakuRaku_PopMessage() != 0) {
        }
        if ((*(UnkStruct_0207958c_g *)&sRakuRaku).f10 != 0) {
            break;
        }
        j = 0;
        if (best >= (*(UnkStruct_0207958c_g *)&sRakuRaku).f70) {
            ret = -6;
            goto end;
        }
        {
            u8 *bss = (*(UnkStruct_0207958c_g *)&sRakuRaku).f5c;
            k = 0;
            if (best > 0) {
                for (; k < best; k++) {
                    memcpy(cur->e[j].ssid, bss + 0xc, 0x20);
                    cur->e[j].ssidLength = *(u16 *)(bss + 0xa);
                    cur->e[j].ssid[*(u16 *)(bss + 0xa)] = 0;
                    cur->e[j].isEncrypted = (*(u16 *)(bss + 0x2c) & 0x10) ? 1 : 0;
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
        if ((*(UnkStruct_0207958c_g *)&sRakuRaku).f38 != 1 && RakuRaku_FindReadyAp((gsLargeInt_t *)cur, (gsLargeInt_t *)prev, &idx)) {
            RakuRakuScanEntry *e = &cur->e[idx];
            u8 *b;
            (*(UnkStruct_0207958c_g *)&sRakuRaku).f18 = idx;
            strcpy(sRakuRakuApSsid, e->ssid);
            b = e->bssid;
            sRakuRakuApBssid[0] = b[0];
            sRakuRakuApBssid[1] = b[1];
            sRakuRakuApBssid[2] = b[2];
            sRakuRakuApBssid[3] = b[3];
            sRakuRakuApBssid[4] = b[4];
            sRakuRakuApBssid[5] = b[5];
            ((void (*)(UnkStruct_0207958c_tmp *))RakuRaku_MacToString)(&tmp);
            break;
        }
        memcpy(prev, cur, size);
        (*(UnkStruct_0207958c_g *)&sRakuRaku).f38 = 2;
        RakuRaku_NotifyStatus();
    }
    if (i >= 30 || ((u32 (*)(void))RakuRaku_GetTimeMs)() > (*(UnkStruct_0207958c_cfg *)&sRakuRakuConfig).fc) {
        ret = -3;
    } else if ((*(UnkStruct_0207958c_g *)&sRakuRaku).f10 != 0) {
        ret = -8;
    } else {
        ret = 1;
    }
end:
    if (cur != NULL) {
        RakuRaku_Free((s32)cur);
    }
    if (prev != NULL) {
        RakuRaku_Free((s32)prev);
    }
    return ret;
}

#pragma thumb reset
