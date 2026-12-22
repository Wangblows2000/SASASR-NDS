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
extern UnkStruct_0211dd74 data_0211dd74;

void func_02077bc4(void *dst, const void *src, u32 n);
void func_02077bd4(void *dst, s32 v, u32 n);
u32 func_02077cf8(const char *s);
s32 func_02076918(const void *p, u32 n);

s32 func_02076720(u16 *p) {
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
    *p = data_0211dd74.f2c & data_0211dd74.f30;
    func_02077bd4(q, 0, 0x154);
    if (*p & 1) {
        func_02077bc4(q, a->key[0], a->len);
        func_02077bc4(q + 6, a->key[1], a->len);
        func_02077bc4(q + 0xc, a->key[2], a->len);
        func_02077bc4(q + 0x12, a->key[3], a->len);
        if (func_02076918(a->name, func_02077cf8(a->name))) {
            goto fail;
        }
        func_02077bc4(q + 0x18, a->name, func_02077cf8(a->name));
    }
    if (*p & 2) {
        func_02077bc4(q + 0x39, b->key[0], b->len);
        func_02077bc4(q + 0x47, b->key[1], b->len);
        func_02077bc4(q + 0x55, b->key[2], b->len);
        func_02077bc4(q + 0x63, b->key[3], b->len);
        if (func_02076918(b->name, func_02077cf8(b->name))) {
            goto fail;
        }
        func_02077bc4(q + 0x71, b->name, func_02077cf8(b->name));
    }
    if (*p & 4) {
        if (func_02076918(c->key[0], c->len - 1)) {
            goto fail;
        }
        func_02077bc4(q + 0x92, c->key[0], c->len);
        if (func_02076918(c->name, func_02077cf8(c->name))) {
            goto fail;
        }
        func_02077bc4(q + 0xd2, c->name, func_02077cf8(c->name));
    }
    if (*p & 8) {
        if (func_02076918(d->key[0], d->len - 1)) {
            goto fail;
        }
        func_02077bc4(q + 0xf3, d->key[0], d->len);
        if (func_02076918(d->name, func_02077cf8(d->name))) {
            goto fail;
        }
        func_02077bc4(q + 0x133, d->name, func_02077cf8(d->name));
    }
    ((u8 *)p)[0x116] = 0;
    return 0;
fail:
    func_02077bd4(q, 0, 0x154);
    return -1;
}

#pragma thumb reset
