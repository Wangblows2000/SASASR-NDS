#include <nitro/types.h>
#include "base.h"

typedef struct UnkImg_020c409c UnkImg_020c409c;
typedef union UnkOam_020c409c UnkOam_020c409c;
typedef struct UnkRnd_020c409c UnkRnd_020c409c;

union UnkOam_020c409c {
    u32 attr01;
    struct {
        u32 y : 8;
        u32 rsMode : 2;
        u32 objMode : 2;
        u32 mosaic : 1;
        u32 colorMode : 1;
        u32 shape : 2;
        u32 x : 9;
        u32 rsParam : 3;
        u32 hFlip : 1;
        u32 vFlip : 1;
        u32 size : 2;
    } b;
};

struct UnkImg_020c409c {
    u8 pad0[0xc];
    u8 data[1];
};

struct UnkRnd_020c409c {
    u8 pad0[8];
    UnkImg_020c409c *img;   /* 0x08 */
    u8 padc[8];
    s32 f14;                /* 0x14 */
    s32 f18;                /* 0x18 */
    u8 pad1c[8];
    s32 flip;               /* 0x24 */
    u8 pad28[0x18];
    u8 mtx[1];              /* 0x40 */
};

#pragma thumb on

extern UnkRnd_020c409c *pTheInstance_;
extern const u16 NNSi_objSizeWTbl[3][4];
extern const u16 NNSi_objSizeHTbl[3][4];
void G3_LoadMtx43(void *p);
BOOL NNS_G2dIsRndCoreFlipH(UnkRnd_020c409c *r);
BOOL NNS_G2dIsRndCoreFlipV(UnkRnd_020c409c *r);
void NNS_G2dDrawOneOam3DDirectWithPosFast(s32 x, s32 y, s32 z, UnkOam_020c409c *oam, void *img, s32 a, s32 b);

static inline s32 GetX(const UnkOam_020c409c *oam) {
    s32 x = oam->b.x;
    if (x > 0xff) x = (s16)(x | 0xff00);
    return x;
}

static inline s32 GetY(const UnkOam_020c409c *oam) {
    s32 y = oam->b.y;
    if (y > 0x7f) y = (s16)(y | 0xff00);
    return y;
}

void DrawOamToSurface3D_(UnkOam_020c409c *oam) {
    G3_LoadMtx43(pTheInstance_->mtx);
    if (pTheInstance_->flip) {
        s32 shape = oam->attr01 & 0xc000c000;
        s16 px;
        u16 py;
        u32 h;
        u32 v;
        u32 a;
        u32 hf;
        if (NNS_G2dIsRndCoreFlipH(pTheInstance_)) {
            s32 t = GetX(oam);
            t += NNSi_objSizeWTbl[(shape & 0xc000) >> 14][(shape & 0xc0000000) >> 30];
            px = (u16)-t;
        } else {
            px = (u16)GetX(oam);
        }
        if (NNS_G2dIsRndCoreFlipV(pTheInstance_)) {
            s32 t = GetY(oam);
            t += NNSi_objSizeHTbl[(shape & 0xc000) >> 14][(shape & 0xc0000000) >> 30];
            py = -t;
        } else {
            py = GetY(oam);
        }
        hf = oam->b.hFlip;
        h = NNS_G2dIsRndCoreFlipH(pTheInstance_);
        h ^= hf;
        hf = oam->b.vFlip;
        v = NNS_G2dIsRndCoreFlipV(pTheInstance_) ^ hf;
        a = oam->attr01;
        a = (a & 0xefffffff) | (h << 28);
        a = (a & 0xdfffffff) | (v << 29);
        oam->attr01 = a;
        NNS_G2dDrawOneOam3DDirectWithPosFast((s16)px, (s16)py, -1, oam, pTheInstance_->img->data, pTheInstance_->f14, pTheInstance_->f18);
    } else {
        NNS_G2dDrawOneOam3DDirectWithPosFast(GetX(oam), GetY(oam), -1, oam, pTheInstance_->img->data, pTheInstance_->f14, pTheInstance_->f18);
    }
}

#pragma thumb reset
