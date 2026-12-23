// cc: 2.0/sp1p5
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

typedef struct UnkStruct_0211dd74_AOSS_ExportSettings UnkStruct_0211dd74_AOSS_ExportSettings;

struct UnkStruct_0211dd74_AOSS_ExportSettings {
    u8 pad0[0x2c];
    u32 f2c;
    u32 f30;
};

#pragma thumb on

s32 AOSS_ExportSettings(u16 *p) {
    AossWepInfo *c;
    u8 *q;
    AossWepInfo *a;
    AossWepInfo *b;
    AossWepInfo *d;
    c = &data_0211e69c;
    q = (u8 *)p + 0x117;
    a = &data_0211e43c;
    b = &data_0211e56c;
    d = &data_0211e70c;

    if (q == 0) {
        return -1;
    }
    *p = (*(UnkStruct_0211dd74_AOSS_ExportSettings *)&sAossState).f2c & (*(UnkStruct_0211dd74_AOSS_ExportSettings *)&sAossState).f30;
    ((void (*)(void *, s32, u32))AOSS_MemSet)(q, 0, 0x154);
    if (*p & 1) {
        AOSS_MemCpy((s32)q, (s32)a->key[0], a->keyLength);
        AOSS_MemCpy((s32)(q + 6), (s32)a->key[1], a->keyLength);
        AOSS_MemCpy((s32)(q + 0xc), (s32)a->key[2], a->keyLength);
        AOSS_MemCpy((s32)(q + 0x12), (s32)a->key[3], a->keyLength);
        if (AOSS_CheckPrintable(a->ssid, AOSS_StrLen(a->ssid))) {
            goto fail;
        }
        AOSS_MemCpy((s32)(q + 0x18), (s32)a->ssid, AOSS_StrLen(a->ssid));
    }
    if (*p & 2) {
        AOSS_MemCpy((s32)(q + 0x39), (s32)b->key[0], b->keyLength);
        AOSS_MemCpy((s32)(q + 0x47), (s32)b->key[1], b->keyLength);
        AOSS_MemCpy((s32)(q + 0x55), (s32)b->key[2], b->keyLength);
        AOSS_MemCpy((s32)(q + 0x63), (s32)b->key[3], b->keyLength);
        if (AOSS_CheckPrintable(b->ssid, AOSS_StrLen(b->ssid))) {
            goto fail;
        }
        AOSS_MemCpy((s32)(q + 0x71), (s32)b->ssid, AOSS_StrLen(b->ssid));
    }
    if (*p & 4) {
        if (AOSS_CheckPrintable(c->key[0], c->keyLength - 1)) {
            goto fail;
        }
        AOSS_MemCpy((s32)(q + 0x92), (s32)c->key[0], c->keyLength);
        if (AOSS_CheckPrintable(c->ssid, AOSS_StrLen(c->ssid))) {
            goto fail;
        }
        AOSS_MemCpy((s32)(q + 0xd2), (s32)c->ssid, AOSS_StrLen(c->ssid));
    }
    if (*p & 8) {
        if (AOSS_CheckPrintable(d->key[0], d->keyLength - 1)) {
            goto fail;
        }
        AOSS_MemCpy((s32)(q + 0xf3), (s32)d->key[0], d->keyLength);
        if (AOSS_CheckPrintable(d->ssid, AOSS_StrLen(d->ssid))) {
            goto fail;
        }
        AOSS_MemCpy((s32)(q + 0x133), (s32)d->ssid, AOSS_StrLen(d->ssid));
    }
    ((u8 *)p)[0x116] = 0;
    return 0;
fail:
    ((void (*)(void *, s32, u32))AOSS_MemSet)(q, 0, 0x154);
    return -1;
}

#pragma thumb reset
