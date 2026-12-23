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

extern UnkG_0200d004 *gGameData;
extern UnkRacer_0200d004 *gRacers[];
extern UnkList_0200d004 *gMinimap;
extern s16 FX_SinCosTable_[];

void MinimapItem_SetOwner(u8 *p, UnkRacer_0200d004 *r);
fx32 FX_Mul(fx32 a, fx32 b);
fx32 FX_Div(fx32 a, fx32 b);
void MinimapBackground_SetScroll(UnkSpr_0200d004 *s, s32 x, s32 y);
void Minimap_PlaceIcons(UnkList_0200d004 *l, fx32 scale, s32 x, s32 y, u8 f);

#define FX(v) ((s32)((v) > 0 ? (float)((v) << 12) + 0.5f : (float)((v) << 12) - 0.5f))
#pragma thumb on

static inline fx32 Rot(fx32 x, fx32 z, fx32 m, fx32 n)
{
    return FX_Mul(x, m) + FX_Mul(z, n);
}

void HudMinimap_Update(UnkStruct_0200d004 *self)
{
    s32 n; s32 i; UnkRacer_0200d004 *r;
    if (self->f4c == 0) {
        n = gGameData->fb0c;
        for (i = 0; i < n; i++) {
            r = gRacers[i];
            if (r->f764->f114 != 0) {
                self->f4c = r;
                MinimapItem_SetOwner(&self->f38, r);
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

    if (gMinimap != 0 && (self->f2c = gMinimap->f0) != 0) {
        UnkPos_0200d004 *p = self->f2c->fc;
        u16 idx = (u16)(((u64)(s64)self->f18 * 0xb60b60b60bULL + 0x80000000000ULL) >> 44);
        int s = FX_SinCosTable_[(idx >> 4) * 2];
        int c = FX_SinCosTable_[(idx >> 4) * 2 + 1];
        fx32 rx, ry;
        s16 x, y;
        rx = Rot(p->f4, p->fc, c, s);
        ry = Rot(p->f4, p->fc, -s, c);
        x = (s16)((FX_Div(rx, self->f8) >> 12) - self->f10);
        y = (s16)(self->f14 + (FX_Div(ry, self->fc) >> 12));
        if (self->f30 != 0) {
            if (self->f7) {
                MinimapBackground_SetScroll(self->f30, 0x37, -0x2c);
            } else {
                MinimapBackground_SetScroll(self->f30, (s16)(x + 2), (s16)(y - 0x38));
            }
        }
    }

    if (self->f2c != 0) {
        UnkPos_0200d004 *p = self->f2c->fc;
        u16 idx = (u16)(((u64)(s64)self->f18 * 0xb60b60b60bULL + 0x80000000000ULL) >> 44);
        int s = FX_SinCosTable_[(idx >> 4) * 2];
        int c = FX_SinCosTable_[(idx >> 4) * 2 + 1];
        fx32 rx, ry;
        s32 x, y;
        fx32 scale;
        rx = Rot(p->f4, p->fc, c, s);
        ry = Rot(p->f4, p->fc, -s, c);
        x = FX_Div(rx, self->f8) - FX(self->f10) + 0x2000;
        y = FX_Div(ry, self->fc) - -FX(self->f14) - 0x38000;
        scale = FX_Div(0x1000, self->f30->f8);
        if (gMinimap != 0) {
            Minimap_PlaceIcons(gMinimap, scale, x, y, self->f7);
        }
    }
}

#pragma thumb reset
