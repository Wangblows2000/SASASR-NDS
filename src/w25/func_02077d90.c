// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 mask;
    u8 val;
    u8 pad3;
} UnkStruct_0210d4e4;

typedef struct {
    u8 pad0[4];
    u8 f4[6];
    u16 fa;
    u8 fc[0x20];
    u8 pad2c[0];
    u16 f2c;
    u16 f2e;
    u16 f30;
    u16 f32;
    u8 pad34[2];
    u16 f36;
} UnkStruct_02077d90_src;

typedef struct {
    u32 f0;
    u8 f4[0x20];
    u32 f24;
    u8 pad28[8];
    u8 f30[6];
    u8 pad36[2];
    u32 f38;
    u8 f3c[0x10];
    u32 f4c;
    u32 f50;
} UnkStruct_02077d90_dst;

extern UnkStruct_0210d4e4 data_0210d4e4[];

void func_020d5058(const void *src, void *dst, u32 n);

void func_02077d90(UnkStruct_02077d90_src *s, UnkStruct_02077d90_dst *d) {
    s32 i;
    s32 n;
    d->f0 = s->fa;
    func_020d5058(s->fc, d->f4, 0x20);
    d->f24 = s->f36;
    func_020d5058(s->f4, d->f30, 6);
    n = 0;
    for (i = 0; i < 12; i++) {
        if (data_0210d4e4[i].mask & s->f30) {
            d->f3c[n] = data_0210d4e4[i].val;
            if (data_0210d4e4[i].mask & s->f2e) {
                d->f3c[n] |= 0x80;
            }
            n++;
        }
    }
    d->f38 = n;
    d->f4c = s->f32;
    i = s->f2c & 3;
    if (i == 1) {
        d->f50 = 1;
    } else if (i == 2) {
        d->f50 = 2;
    } else {
        d->f50 = 0;
    }
}

#pragma thumb reset
