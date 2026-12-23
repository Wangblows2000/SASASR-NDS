#include <nitro/types.h>

#pragma thumb on

typedef struct UnkMtx_021252cc {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 tx;
    s32 ty;
} UnkMtx_021252cc;

typedef struct UnkCb_020c2174 {
    u8 pad0[0x40];
    void (*draw)(void *r, struct UnkCb_020c2174 *cb, u32 p1, u32 p2, UnkMtx_021252cc *m);
} UnkCb_020c2174;

typedef struct UnkRenderer_020c2174 {
    u8 pad0[0x74];
    UnkCb_020c2174 *cb;
    u8 pad78[0xc];
    u32 flags;
    u16 priority;
    u16 cParam;
    u32 mode;
    u32 mosaic;
    u16 cParamAdd;
} UnkRenderer_020c2174;

typedef struct UnkStruct_0212513c {
    u32 unk0;
    u32 flag;
    UnkRenderer_020c2174 *rnd;
    u32 idx;
} UnkStruct_0212513c;

typedef struct UnkStruct_02113a38 {
    u8 pad0[0x18];
    s32 tx;
    s32 ty;
} UnkStruct_02113a38;

typedef struct UnkOam_020c2174 {
    u32 attr01;
    union {
        u32 attr23;
        u16 attr2;
        struct {
            u32 charNo : 10;
            u32 priority : 2;
            u32 cParam : 4;
            u32 attr3 : 16;
        } b;
    } u;
} UnkOam_020c2174;

typedef struct UnkStruct_020c2174 {
    u8 pad0[0x38];
    UnkOam_020c2174 oam;
} UnkStruct_020c2174;

extern UnkStruct_0212513c currentMtxCachePos_;
extern UnkMtx_021252cc mtxStack_[];
extern UnkStruct_02113a38 firstSRTransformedMtxIdx_;
extern UnkMtx_021252cc mtxI_;
s32 NNS_G2dGetRendererPaletteTbl(UnkRenderer_020c2174 *r);
s32 NNS_G2dGetPaletteTableValue(s32 p0, s32 p1);

static inline UnkMtx_021252cc *GetCurMtx(void) {
    if (currentMtxCachePos_.flag) {
        firstSRTransformedMtxIdx_.tx = mtxStack_[currentMtxCachePos_.idx].tx;
        firstSRTransformedMtxIdx_.ty = mtxStack_[currentMtxCachePos_.idx].ty;
        return &mtxI_;
    }
    return &mtxStack_[currentMtxCachePos_.idx];
}

void RndCoreCBFuncBeforeOBJ_(UnkStruct_020c2174 *o, u32 p1, u32 p2) {
    UnkOam_020c2174 *oam = &o->oam;
    s32 r = NNS_G2dGetRendererPaletteTbl(currentMtxCachePos_.rnd);
    if (r != 0) {
        oam->u.b.cParam = NNS_G2dGetPaletteTableValue(r, (u16)((oam->u.attr2 & 0xf000) >> 12));
    }
    if (*(volatile u32 *)&currentMtxCachePos_.rnd->flags != 0) {
        if (currentMtxCachePos_.rnd->flags & 1) {
            oam->u.b.priority = currentMtxCachePos_.rnd->priority;
        }
        if (currentMtxCachePos_.rnd->flags & 2) {
            oam->u.b.cParam = currentMtxCachePos_.rnd->cParam;
        }
        if (currentMtxCachePos_.rnd->flags & 0x10) {
            oam->u.b.cParam = oam->u.b.cParam + currentMtxCachePos_.rnd->cParamAdd;
        }
        if (currentMtxCachePos_.rnd->flags & 4) {
            if (currentMtxCachePos_.rnd->mosaic) {
                oam->attr01 |= 0x1000;
            } else {
                oam->attr01 &= ~0x1000;
            }
        }
        if (currentMtxCachePos_.rnd->flags & 8) {
            s32 c = (oam->u.attr2 & 0xf000) >> 12;
            u32 mode = currentMtxCachePos_.rnd->mode;
            oam->attr01 &= ~0xc00;
            oam->attr01 |= mode << 10;
            oam->u.attr2 = (u16)((*(volatile u16 *)&oam->u.attr2 & ~0xf000) | (c << 12));
        }
    }
    {
        UnkRenderer_020c2174 *rnd = currentMtxCachePos_.rnd;
        UnkCb_020c2174 *cb = rnd->cb;
        if (cb->draw != 0) {
            cb->draw(rnd, cb, p1, p2, GetCurMtx());
        }
    }
}

#pragma thumb reset
