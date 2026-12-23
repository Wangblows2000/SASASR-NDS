// cc: 2.0/sp1p5
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u32 len;
    char name[0x28];
    u8 key[4][0x40];
} UnkCred_02076720;

typedef struct {
    u8 pad0[0x2c];
    u32 f2c;
    u32 f30;
} UnkStruct_0211dd74;

extern UnkCred_02076720 data_0211e43c;
extern UnkCred_02076720 data_0211e56c;
extern UnkCred_02076720 data_0211e69c;
extern UnkCred_02076720 data_0211e70c;
extern UnkStruct_0211dd74 sAossState;

void AOSS_MemCpy(void *dst, const void *src, u32 n);
void AOSS_MemSet(void *dst, s32 v, u32 n);
u32 AOSS_StrLen(const char *s);
s32 AOSS_CheckPrintable(const void *p, u32 n);

s32 AOSS_ExportSettings(u16 *p) {
    UnkCred_02076720 *c;
    u8 *q;
    UnkCred_02076720 *a;
    UnkCred_02076720 *b;
    UnkCred_02076720 *d;
    c = &data_0211e69c;
    q = (u8 *)p + 0x117;
    a = &data_0211e43c;
    b = &data_0211e56c;
    d = &data_0211e70c;

    if (q == 0) {
        return -1;
    }
    *p = sAossState.f2c & sAossState.f30;
    AOSS_MemSet(q, 0, 0x154);
    if (*p & 1) {
        AOSS_MemCpy(q, a->key[0], a->len);
        AOSS_MemCpy(q + 6, a->key[1], a->len);
        AOSS_MemCpy(q + 0xc, a->key[2], a->len);
        AOSS_MemCpy(q + 0x12, a->key[3], a->len);
        if (AOSS_CheckPrintable(a->name, AOSS_StrLen(a->name))) {
            goto fail;
        }
        AOSS_MemCpy(q + 0x18, a->name, AOSS_StrLen(a->name));
    }
    if (*p & 2) {
        AOSS_MemCpy(q + 0x39, b->key[0], b->len);
        AOSS_MemCpy(q + 0x47, b->key[1], b->len);
        AOSS_MemCpy(q + 0x55, b->key[2], b->len);
        AOSS_MemCpy(q + 0x63, b->key[3], b->len);
        if (AOSS_CheckPrintable(b->name, AOSS_StrLen(b->name))) {
            goto fail;
        }
        AOSS_MemCpy(q + 0x71, b->name, AOSS_StrLen(b->name));
    }
    if (*p & 4) {
        if (AOSS_CheckPrintable(c->key[0], c->len - 1)) {
            goto fail;
        }
        AOSS_MemCpy(q + 0x92, c->key[0], c->len);
        if (AOSS_CheckPrintable(c->name, AOSS_StrLen(c->name))) {
            goto fail;
        }
        AOSS_MemCpy(q + 0xd2, c->name, AOSS_StrLen(c->name));
    }
    if (*p & 8) {
        if (AOSS_CheckPrintable(d->key[0], d->len - 1)) {
            goto fail;
        }
        AOSS_MemCpy(q + 0xf3, d->key[0], d->len);
        if (AOSS_CheckPrintable(d->name, AOSS_StrLen(d->name))) {
            goto fail;
        }
        AOSS_MemCpy(q + 0x133, d->name, AOSS_StrLen(d->name));
    }
    ((u8 *)p)[0x116] = 0;
    return 0;
fail:
    AOSS_MemSet(q, 0, 0x154);
    return -1;
}

#pragma thumb reset
