#include <nitro/types.h>

typedef struct {
    u8 pad0[0x114];
    s32 f114;
} UnkSub_0200d004;

typedef struct {
    u8 pad0[0x764];
    UnkSub_0200d004 *f764;
} UnkRacer_0200d004;

typedef struct {
    u8 pad0[0xb0c];
    s32 fb0c;
} UnkG_0200d004;

typedef struct {
    u8 pad0[4];
    fx32 f4;
    u8 pad8[4];
    fx32 fc;
} UnkPos_0200d004;

typedef struct {
    u8 pad0[0xc];
    UnkPos_0200d004 *fc;
} UnkCam_0200d004;

typedef struct {
    UnkCam_0200d004 *f0;
} UnkList_0200d004;

typedef struct {
    u8 pad0[8];
    fx32 f8;
} UnkSpr_0200d004;

typedef struct {
    u8 pad0[0x20];
    s32 f20;
} UnkAnim_0200d004;

typedef struct {
    u8 pad0[7];
    u8 f7;
    fx32 f8;
    fx32 fc;
    s32 f10;
    s32 f14;
    s32 f18;
    u8 pad1c[0x2c - 0x1c];
    UnkCam_0200d004 *f2c;
    UnkSpr_0200d004 *f30;
    u8 pad34[4];
    u8 f38;
    u8 pad39[0x48 - 0x39];
    UnkAnim_0200d004 *f48;
    UnkRacer_0200d004 *f4c;
} UnkStruct_0200d004;

extern UnkG_0200d004 *data_027e0064;
extern UnkRacer_0200d004 *data_027e0074[];
extern UnkList_0200d004 *data_02114600;
extern s16 data_020fe5b8[];

void func_0200d370(u8 *p, UnkRacer_0200d004 *r);
fx32 func_020ce1a4(fx32 a, fx32 b);
fx32 func_020cd8e8(fx32 a, fx32 b);
void func_02006ce0(UnkSpr_0200d004 *s, s32 x, s32 y);
void func_0200c870(UnkList_0200d004 *l, fx32 scale, s32 x, s32 y, u8 f);

#define FX(v) ((s32)((v) > 0 ? (float)((v) << 12) + 0.5f : (float)((v) << 12) - 0.5f))
#pragma thumb on

static inline fx32 Rot(fx32 x, fx32 z, fx32 m, fx32 n)
{
    return func_020ce1a4(x, m) + func_020ce1a4(z, n);
}

void func_0200d004(UnkStruct_0200d004 *self)
{
    s32 n; s32 i; UnkRacer_0200d004 *r;
    if (self->f4c == 0) {
        n = data_027e0064->fb0c;
        for (i = 0; i < n; i++) {
            r = data_027e0074[i];
            if (r->f764->f114 != 0) {
                self->f4c = r;
                func_0200d370(&self->f38, r);
                self->f38 = 1;
                self->f48->f20 = (u16)(self->f48->f20 + 0x200);
                break;
            }
        }
    } else if (self->f4c->f764->f114 == 0) {
        self->f4c = 0;
        self->f38 = 0;
    } else {
        self->f48->f20 = (u16)(self->f48->f20 + 0x200);
    }

    if (data_02114600 != 0 && (self->f2c = data_02114600->f0) != 0) {
        UnkPos_0200d004 *p = self->f2c->fc;
        u16 idx = (u16)(((u64)(s64)self->f18 * 0xb60b60b60bULL + 0x80000000000ULL) >> 44);
        int s = data_020fe5b8[(idx >> 4) * 2];
        int c = data_020fe5b8[(idx >> 4) * 2 + 1];
        fx32 rx, ry;
        s16 x, y;
        rx = Rot(p->f4, p->fc, c, s);
        ry = Rot(p->f4, p->fc, -s, c);
        x = (s16)((func_020cd8e8(rx, self->f8) >> 12) - self->f10);
        y = (s16)(self->f14 + (func_020cd8e8(ry, self->fc) >> 12));
        if (self->f30 != 0) {
            if (self->f7) {
                func_02006ce0(self->f30, 0x37, -0x2c);
            } else {
                func_02006ce0(self->f30, (s16)(x + 2), (s16)(y - 0x38));
            }
        }
    }

    if (self->f2c != 0) {
        UnkPos_0200d004 *p = self->f2c->fc;
        u16 idx = (u16)(((u64)(s64)self->f18 * 0xb60b60b60bULL + 0x80000000000ULL) >> 44);
        int s = data_020fe5b8[(idx >> 4) * 2];
        int c = data_020fe5b8[(idx >> 4) * 2 + 1];
        fx32 rx, ry;
        s32 x, y;
        fx32 scale;
        rx = Rot(p->f4, p->fc, c, s);
        ry = Rot(p->f4, p->fc, -s, c);
        x = func_020cd8e8(rx, self->f8) - FX(self->f10) + 0x2000;
        y = func_020cd8e8(ry, self->fc) - -FX(self->f14) - 0x38000;
        scale = func_020cd8e8(0x1000, self->f30->f8);
        if (data_02114600 != 0) {
            func_0200c870(data_02114600, scale, x, y, self->f7);
        }
    }
}

#pragma thumb reset
