#include <nitro/types.h>
#include "libs/DWC/util/util_config.h"
#include "libs/DWC/bm/dwc_backup.h"
#include "libs/DWC/bm/dwc_bm_init.h"
#include "libs/DWC/bm/dwc_util_wifiidtool.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_string.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/strtoul.h"
#include "libs/NitroSDK/math/crc.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_printf.h"

typedef struct UnkWork_020889d4 UnkWork_020889d4;
typedef struct UnkWork_02089068 UnkWork_02089068;
typedef struct W62WifiSet W62WifiSet;
typedef struct W62WifiWork_DWCUtilConfig_ImportAoss W62WifiWork_DWCUtilConfig_ImportAoss;
typedef struct W62WifiWork_DWCUtilConfig_ImportRakuRaku W62WifiWork_DWCUtilConfig_ImportRakuRaku;

struct W62WifiSet {
    u8 f0[0x40];
    u8 ssid[0x20];       /* 0x40 */
    u8 f60[0x20];        /* 0x60 */
    u8 key[4][0x10];     /* 0x80 */
    u8 padc0[0xd1 - 0xc0];
    u8 fd1[5];
    u8 fd6[5];
    u8 fdb[5];
    u8 fe0[5];
    u8 pade5;
    u8 mode : 2;         /* 0xe6 */
    u8 type : 6;
    u8 fe7;
    u8 pade8[0xf0 - 0xe8];
    u8 ff0[4];
    u8 padf4;
    u8 ff5;
    u8 ff6;
};

struct W62WifiWork_DWCUtilConfig_ImportAoss {
    u8 pad0[0x400];
    W62WifiSet s;        /* 0x400 */
};

struct W62WifiWork_DWCUtilConfig_ImportRakuRaku {
    u8 pad0[0x400];
    DWCUtilApSetting s;        /* 0x400 */
};

struct UnkWork_020889d4 {
    u8 pad0[0x480];
    u8 key[0x10];
    u8 pad490[0x4e6 - 0x490];
    u8 mode : 2;
    u8 type : 6;
};

struct UnkWork_02089068 {
    DWCApPage slot[4];
    u8 pad400[0x4f8 - 0x400];
    u8 crctab[1];
};

#pragma thumb on

void DWCUtilConfig_Create(void) {
    s32 t0 = ((s32 (*)())DWCUtilHeap_Alloc)(0x6f8, 0x20);
    *(u32 *)((u8 *)&sWork_util_config) = t0;
    MATHi_CRC16InitTableRev((u16 *)(t0 + 0x4f8), 0xa001);
    DWCi_BACKUPlRead(*(u32 *)((u8 *)&sWork_util_config));
}

void DWCUtilConfig_Destroy(void) {
    DWCUtilHeap_FreeAndClear(((u8 *)&sWork_util_config));
}

s32 DWCUtilConfig_GetEdited(void) {
    return (*(u32 *)((u8 *)&sWork_util_config) + 0x400);
}

void DWCUtilConfig_SetAutoIp(s32 p0) {
    *(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_config) + 0x4f5) = p0;
}

void DWCUtilConfig_SetAutoDns(s32 p0) {
    *(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_config) + 0x4f6) = p0;
}

void DWCUtilConfig_SetSsid(s32 p0) {
    MI_CpuCopy8((const void *)p0, (void *)(*(u32 *)((u8 *)&sWork_util_config) + 0x440), 0x20);
    *(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_config) + 0x4e7) = 0;
}

void DWCUtilConfig_SetWepKey(const u8 *key) {
    s32 i;
    s32 len;
    u8 *dst;
    s32 hi;

    MI_CpuFill8((*(UnkWork_020889d4 * *)&sWork_util_config)->key, 0, 0x10);
    len = DWCUtilString_GetLength(key, 0x20);
    switch (len) {
    case 0:
    case 10:
    case 0x1a:
    case 0x20:
        (*(UnkWork_020889d4 * *)&sWork_util_config)->type = 0;
        dst = (*(UnkWork_020889d4 * *)&sWork_util_config)->key;
        for (i = 0; i < len; i += 2) {
            hi = DWCUtilConfig_HexCharToValue(key[i]);
            *dst++ = (hi << 4) + DWCUtilConfig_HexCharToValue(key[i + 1]);
        }
        break;
    default:
        (*(UnkWork_020889d4 * *)&sWork_util_config)->type = 1;
        MI_CpuCopy8(key, (*(UnkWork_020889d4 * *)&sWork_util_config)->key, 0x10);
        break;
    }
    switch (len) {
    case 0:
        (*(UnkWork_020889d4 * *)&sWork_util_config)->mode = 0;
        break;
    case 5:
    case 10:
        (*(UnkWork_020889d4 * *)&sWork_util_config)->mode = 1;
        break;
    case 13:
    case 0x1a:
        (*(UnkWork_020889d4 * *)&sWork_util_config)->mode = 2;
        break;
    default:
        (*(UnkWork_020889d4 * *)&sWork_util_config)->mode = 3;
        break;
    }
}

void DWCUtilConfig_SetIpAddr(s32 p0) {
    ((s32 (*)())DWCUtilConfig_ParseIpAddr)(p0, (*(u32 *)((u8 *)&sWork_util_config) + 0x4c0), *(u32 *)((u8 *)&sWork_util_config));
}

void DWCUtilConfig_SetNetmask(s32 p0) {
    ((s32 (*)())DWCUtilConfig_ParseIpAddr)(p0, (*(u32 *)((u8 *)&sWork_util_config) + 0x4f0), *(u32 *)((u8 *)&sWork_util_config));
}

void DWCUtilConfig_SetGateway(s32 p0) {
    ((s32 (*)())DWCUtilConfig_ParseIpAddr)(p0, (*(u32 *)((u8 *)&sWork_util_config) + 0x4c4), *(u32 *)((u8 *)&sWork_util_config));
}

void DWCUtilConfig_SetDns1(s32 p0) {
    ((s32 (*)())DWCUtilConfig_ParseIpAddr)(p0, (*(u32 *)((u8 *)&sWork_util_config) + 0x4c8), *(u32 *)((u8 *)&sWork_util_config));
}

void DWCUtilConfig_SetDns2(s32 p0) {
    ((s32 (*)())DWCUtilConfig_ParseIpAddr)(p0, (*(u32 *)((u8 *)&sWork_util_config) + 0x4cc), *(u32 *)((u8 *)&sWork_util_config));
}

void DWCUtilConfig_GetSsid(s32 p0) {
    MI_CpuCopy8((const void *)(*(u32 *)((u8 *)&sWork_util_config) + 0x440), (void *)p0, 0x20);
}

void DWCUtilConfig_FormatIpAddr(s32 p0) {
    OS_SPrintf((void *)p0, data_0210e280, *(u8 *)(*(u32 *)((u8 *)&sWork_util_config) + 0x4c0), *(u8 *)((u8 *)(*(u32 *)((u8 *)&sWork_util_config) + 0x4c0) + 0x1), *(u8 *)((u8 *)(*(u32 *)((u8 *)&sWork_util_config) + 0x4c0) + 0x2), *(u8 *)((u8 *)(*(u32 *)((u8 *)&sWork_util_config) + 0x4c0) + 0x3));
}

void DWCUtilConfig_FormatNetmask(s32 p0) {
    OS_SPrintf((void *)p0, data_0210e280, *(u8 *)(*(u32 *)((u8 *)&sWork_util_config) + 0x4f0), *(u8 *)((u8 *)(*(u32 *)((u8 *)&sWork_util_config) + 0x4f0) + 0x1), *(u8 *)((u8 *)(*(u32 *)((u8 *)&sWork_util_config) + 0x4f0) + 0x2), *(u8 *)((u8 *)(*(u32 *)((u8 *)&sWork_util_config) + 0x4f0) + 0x3));
}

void DWCUtilConfig_FormatGateway(s32 p0) {
    OS_SPrintf((void *)p0, data_0210e280, *(u8 *)(*(u32 *)((u8 *)&sWork_util_config) + 0x4c4), *(u8 *)((u8 *)(*(u32 *)((u8 *)&sWork_util_config) + 0x4c4) + 0x1), *(u8 *)((u8 *)(*(u32 *)((u8 *)&sWork_util_config) + 0x4c4) + 0x2), *(u8 *)((u8 *)(*(u32 *)((u8 *)&sWork_util_config) + 0x4c4) + 0x3));
}

void DWCUtilConfig_FormatDns1(s32 p0) {
    OS_SPrintf((void *)p0, data_0210e280, *(u8 *)(*(u32 *)((u8 *)&sWork_util_config) + 0x4c8), *(u8 *)((u8 *)(*(u32 *)((u8 *)&sWork_util_config) + 0x4c8) + 0x1), *(u8 *)((u8 *)(*(u32 *)((u8 *)&sWork_util_config) + 0x4c8) + 0x2), *(u8 *)((u8 *)(*(u32 *)((u8 *)&sWork_util_config) + 0x4c8) + 0x3));
}

void DWCUtilConfig_FormatDns2(s32 p0) {
    OS_SPrintf((void *)p0, data_0210e280, *(u8 *)(*(u32 *)((u8 *)&sWork_util_config) + 0x4cc), *(u8 *)((u8 *)(*(u32 *)((u8 *)&sWork_util_config) + 0x4cc) + 0x1), *(u8 *)((u8 *)(*(u32 *)((u8 *)&sWork_util_config) + 0x4cc) + 0x2), *(u8 *)((u8 *)(*(u32 *)((u8 *)&sWork_util_config) + 0x4cc) + 0x3));
}

s32 DWCUtilConfig_GetStatus(s32 p0) {
    return *(u8 *)((*(u32 *)((u8 *)&sWork_util_config) + ((s32)p0 << 8)) + 0xe7);
}

void DWCUtilConfig_BeginEdit(s32 i) {
    UnkStruct_02120364 *w = sWork_util_config;

    w->s[4].b = w->s[i].b;
    w->s[4].u.c.idx = i;
    if (memcmp(w->s[i].b.fc0, kZeroIpAddr_util_config, 4) != 0) {
        sWork_util_config->s[4].u.c.f4f5 = FALSE;
    } else {
        sWork_util_config->s[4].u.c.f4f5 = TRUE;
    }
    if (memcmp(w->s[i].b.fc8, kZeroIpAddr_util_config, 4) != 0 ||
        memcmp(w->s[i].b.fcc, kZeroIpAddr_util_config, 4) != 0) {
        sWork_util_config->s[4].u.c.f4f6 = FALSE;
    } else {
        sWork_util_config->s[4].u.c.f4f6 = TRUE;
    }
    DWCi_BACKUPlConvMaskAddr(w->s[i].b.fd0, sWork_util_config->s[4].u.c.f4f0);
}

/* The slot is addressed by a byte offset; w->s[i] shares one hoisted address instead. */
#define SLOT_02088d10 ((UnkBody_w29_f0 *)(w + off))

void DWCUtilConfig_Save(void) {
    u8 *w = (u8 *)sWork_util_config;
    UnkSlot_w29_100 *cur = (UnkSlot_w29_100 *)(w + 4 * sizeof(UnkSlot_w29_100));
    u32 off = cur->u.c.idx * sizeof(UnkSlot_w29_100);

    *SLOT_02088d10 = cur->b;
    if (cur->u.c.f4f5) {
        MI_CpuFill8(SLOT_02088d10->fc0, 0, 4);
        MI_CpuFill8(SLOT_02088d10->fc4, 0, 4);
        SLOT_02088d10->fd0 = 0;
    } else {
        MI_CpuCopy8(cur->b.fc0, SLOT_02088d10->fc0, 4);
        MI_CpuCopy8(cur->b.fc4, SLOT_02088d10->fc4, 4);
        SLOT_02088d10->fd0 = DWCi_BACKUPlConvMaskCidr(cur->u.c.f4f0);
    }
    if (cur->u.c.f4f6) {
        MI_CpuFill8(SLOT_02088d10->fc8, 0, 8);
    } else {
        MI_CpuCopy8(cur->b.fc8, SLOT_02088d10->fc8, 8);
    }
    DWCUtilConfig_WriteSlot(cur->u.c.idx);
}

#pragma thumb reset

/* wifi connection settings at *sWork_util_config + 0x400 */

#pragma thumb on

void DWCUtilConfig_ImportRakuRaku(const RakuRakuSettings *c) {
    DWCUtilApSetting *s = &(*(W62WifiWork_DWCUtilConfig_ImportRakuRaku * *)&sWork_util_config)->s;
    s32 len = 0;
    s32 i;

    MI_CpuFill8(s->unk_0, 0, 0xef);
    MI_CpuCopy8(((u8 *)&c->ssid), s->ssid, 0x20);
    switch (c->securityType) {
    case 1:
        s->wepMode = 1;
        len = 5;
        break;
    case 2:
        s->wepMode = 2;
        len = 0xd;
        break;
    case 3:
        s->wepMode = 3;
        len = 0x10;
        break;
    default:
        s->wepMode = 0;
        break;
    }
    s->isAsciiKey = 0;
    for (i = 0; i < 4; i++) {
        MI_CpuCopy8(c->key[i], s->wepKey[i], len);
    }
    s->status = 2;
    MI_CpuFill8(((u8 *)&s->consoleId), 0, 4);
    s->consoleId[5] = 1;
    s->consoleId[6] = 1;
    DWCUtilConfig_Save();
}

#pragma thumb reset

/* wifi connection settings at *sWork_util_config + 0x400 */

#pragma thumb on

void DWCUtilConfig_ImportAoss(const UnkCfg_02088ee0 *c) {
    W62WifiSet *s = &(*(W62WifiWork_DWCUtilConfig_ImportAoss * *)&sWork_util_config)->s;

    MI_CpuFill8(s->f0, 0, 0xef);
    MI_CpuCopy8(c->f0, s->fd1, 5);
    MI_CpuCopy8(c->f6, s->fd6, 5);
    MI_CpuCopy8(c->fc, s->fdb, 5);
    MI_CpuCopy8(c->f12, s->fe0, 5);
    MI_CpuCopy8(c->f18, s->f60, 0x20);
    MI_CpuCopy8(c->f39, s->key[0], 0xd);
    MI_CpuCopy8(c->f47, s->key[1], 0xd);
    MI_CpuCopy8(c->f55, s->key[2], 0xd);
    MI_CpuCopy8(c->f63, s->key[3], 0xd);
    MI_CpuCopy8(c->f71, s->ssid, 0x20);
    s->mode = 2;
    s->type = 0;
    s->fe7 = 1;
    MI_CpuFill8(s->ff0, 0, 4);
    s->ff5 = 1;
    s->ff6 = 1;
    DWCUtilConfig_Save();
}

s32 DWCUtilConfig_GetData(void) {
    return *(u32 *)((u8 *)&sWork_util_config);
}

void DWCUtilConfig_EraseSlot(s32 p0) {
    u32 t0 = *(u32 *)((u8 *)&sWork_util_config);
    MI_CpuFill8((void *)(t0 + ((s32)p0 << 8)), 0, 0xef);
    *(u8 *)((t0 + ((s32)p0 << 8)) + 0xe7) = 0xff;
    ((s32 (*)())DWCUtilConfig_WriteSlot)(p0, 0xff);
}

void DWCUtilConfig_EraseAll(void) {
    DWCWiFiInfo tmp;
    s32 i;
    void *p;
    MIi_CpuClear16(0, sWork_util_config->s, sizeof(UnkSlot_w29_100) * 4);
    for (i = 0; i < 3; i++) {
        sWork_util_config->s[i].b.fe7 = 0xff;
    }
    DWCi_AUTH_GetNewWiFiInfo(&tmp);
    p = DWCi_BACKUPlConvWifiInfo(&tmp);
    for (i = 0; i < 2; i++) {
        MI_CpuCopy8(p, sWork_util_config->s[i].u.ff0, 0xe);
    }
    for (i = 0; i < 4; i++) {
        DWCUtilConfig_WriteSlot(i);
    }
}

void DWCUtilConfig_WriteSlot(s32 idx) {
    u8 st = (*(UnkWork_02089068 * *)&sWork_util_config)->slot[idx].type;
    s32 mask = 1 << idx;
    BOOL set = FALSE;
    s32 i;
    s32 en[4];
    u8 buf; /* holds a pointer: the 4-byte store must be wider than the declared object, see below */

    MI_CpuFill8(en, 0, 0x10);
    en[idx] = 1;
    if (idx <= 2) {
        if ((*(UnkWork_02089068 * *)&sWork_util_config)->slot[0].usedMask & mask) {
            set = TRUE;
        }
        if (st == 0xff && set) {
            (*(UnkWork_02089068 * *)&sWork_util_config)->slot[0].usedMask &= (u8)~mask;
            (*(UnkWork_02089068 * *)&sWork_util_config)->slot[1].usedMask &= (u8)~mask;
        } else if (st != 0xff && !set) {
            (*(UnkWork_02089068 * *)&sWork_util_config)->slot[0].usedMask |= (u8)mask;
            (*(UnkWork_02089068 * *)&sWork_util_config)->slot[1].usedMask |= (u8)mask;
        } else {
            goto calc;
        }
        en[1] = 1;
        en[0] = 1;
    }
calc:
    for (i = 0; i < 4; i++) {
        if (en[i]) {
            (*(UnkWork_02089068 * *)&sWork_util_config)->slot[i].crc = MATH_CalcCRC16((*(UnkWork_02089068 * *)&sWork_util_config)->crctab, &(*(UnkWork_02089068 * *)&sWork_util_config)->slot[i], (void *)0xfe);
        }
    }
    /*
     * With `void *buf` the compiler moves the store below the next two loads. It keeps the ROM's order only
     * when the object is declared smaller than the access; the real declaration is unknown.
     */
    *(void **)&buf = ((void * (*)(u32, s32))DWCUtilHeap_Alloc)(0x100, 0x20);
    DWCi_BACKUPlWritePage((u8 *)(*(UnkWork_02089068 * *)&sWork_util_config), en, (u32)(*(void **)&buf));
    DWCUtilHeap_FreeAndClear(&buf);
}

void DWCUtilConfig_ParseIpAddr(const u8 *src, u8 *dst) {
    u8 buf[4];
    s32 i;
    s32 j;
    MI_CpuFill8(buf, 0, 4);
    for (i = 0; i < 4; i++) {
        MI_CpuCopy8(src + i * 3, buf, 3);
        for (j = 0; j < 3; j++) {
            if (buf[j] != 0) {
                break;
            }
            buf[j] = ' ';
        }
        dst[i] = ((s32 (*)(const u8 *))atoi)(buf);
    }
}

s32 DWCUtilConfig_HexCharToValue(s32 p0) {
    if ((u32)(s32)p0 <= (u32)0x39) {
        return (s32)((u8 *)p0 + -0x30);
    }
    if ((u32)(s32)p0 <= (u32)0x46) {
        return (s32)((u8 *)p0 + -0x37);
    }
    return (s32)((u8 *)p0 + -0x57);
}

#pragma thumb reset

