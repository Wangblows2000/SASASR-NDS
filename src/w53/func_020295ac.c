#include <nitro/types.h>

typedef struct {
    u8 pad0[0x1c];
    fx32 f1c;
} UnkStruct_02105d50_020295ac;

typedef struct {
    u8 pad0[0x114];
    s32 f114;
} UnkStruct_020295ac_sub;

typedef struct {
    u8 pad0[0x764];
    UnkStruct_020295ac_sub *f764;
    u8 pad768[0x834 - 0x768];
    s32 f834;
    s32 f838;
    u8 pad83c[0x8c4 - 0x83c];
    fx32 f8c4;
    u8 pad8c8[0xa7c - 0x8c8];
    fx32 fa7c;
    u8 pada80[0xb62 - 0xa80];
    u8 fb62;
} UnkStruct_020295ac;

/* function-local statics with run-time init guards */
extern u32 data_02114da4;
extern fx32 data_02105f88;
extern u32 data_02114db0;
extern u32 data_02114db8;
extern fx32 data_02105f80;
extern UnkStruct_02105d50_020295ac data_02105d50;

fx32 func_020ce1a4(fx32 a, fx32 b);

#pragma thumb on
void func_020295ac(UnkStruct_020295ac *self)
{
    fx32 v;
    fx32 t;

    if (self->f838 != 1)
        return;
    if (!(data_02114da4 & 1)) {
        data_02105f88 = 0xe000;
        data_02114da4 |= 1;
    }
    if (!(data_02114db0 & 1)) {
        data_02114db0 |= 1;
    }
    v = 0;
    t = self->f8c4;
    if (t > 0x4800 && self->f834 != 2) {
        if (t < 0)
            t = -t;
        v = func_020ce1a4(t - 0x4800, 0x1400);
    }
    if (self->f834 == 2)
        return;
    if (!(data_02114db8 & 1)) {
        data_02105f80 = 0xecd;
        data_02114db8 |= 1;
    }
    if (v > data_02105f88)
        v = data_02105f88;
    if (v < data_02105d50.f1c || !self->fb62 || self->f764->f114 == 3 ||
        (self->f764->f114 != 0 && self->f764->f114 != 3))
        v = 0;
    t = func_020ce1a4(v, 0x1000 - data_02105f80);
    v = func_020ce1a4(self->fa7c, data_02105f80);
    self->fa7c = v + t;
}
#pragma thumb reset
