#include <nitro/types.h>

#pragma thumb on

typedef struct UnkMtx_020c2338 {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 tx;
    s32 ty;
} UnkMtx_020c2338;

typedef struct UnkCb_020c2338 {
    u8 pad0[0x10];
    u32 enabled;                     /* 0x10 */
    u32 affine;                      /* 0x14 */
    u8 pad18[0x10];
    s32 x;                           /* 0x28 */
    s32 y;                           /* 0x2c */
    struct UnkCb_020c2338 *next;     /* 0x30 */
} UnkCb_020c2338;

typedef struct UnkRnd_020c2338 {
    u8 pad0[0x70];
    UnkCb_020c2338 *list;            /* 0x70 */
    UnkCb_020c2338 *cur;             /* 0x74 */
    u32 pad78;
    u32 flags;                       /* 0x7c */
} UnkRnd_020c2338;

typedef struct UnkState_020c2338 {
    u32 unk0;
    u32 flag;
    UnkRnd_020c2338 *rnd;
    u32 idx;
} UnkState_020c2338;

typedef struct UnkTmp_020c2338 {
    u16 id;
    u16 pad2;
    u32 pal;
    u8 pad8[0x10];
    s32 tx;
    s32 ty;
} UnkTmp_020c2338;

typedef struct UnkSlot_020c2338 {
    u16 slot;
    u16 key;
    u16 state;
    u16 pad6;
} UnkSlot_020c2338;

typedef struct UnkAff_020c2338 {
    s32 m[8];
} UnkAff_020c2338;

typedef struct UnkCache_020c2338 {
    u16 n;
    u16 pad2;
    UnkAff_020c2338 *tab[1];
} UnkCache_020c2338;

typedef struct UnkCfg_020c2338 {
    u32 unk0;
    u32 cache;
} UnkCfg_020c2338;

extern UnkState_020c2338 currentMtxCachePos_;
extern UnkTmp_020c2338 firstSRTransformedMtxIdx_;
extern UnkCfg_020c2338 data_021260cc;
extern UnkCache_020c2338 mcRenderState_;
extern UnkAff_020c2338 mtxCacheBuffer_[];
extern UnkSlot_020c2338 mtxStateStack_[];
extern UnkMtx_020c2338 mtxStack_[];
extern UnkMtx_020c2338 mtxI_;
extern u32 fxZStack_[];

void NNSi_G2dMCMStoreCurrentMtxToMtxCache(void);
void NNS_G2dSetRndCoreCurrentMtx2D(const UnkMtx_020c2338 *m, UnkAff_020c2338 *a);
void NNS_G2dSetRndCoreCurrentMtx3D(const UnkMtx_020c2338 *m);
void NNS_G2dSetRndCore3DSoftSpriteZvalue(UnkRnd_020c2338 *r, u32 v);
void NNS_G2dSetRndCoreSurface(UnkRnd_020c2338 *r, UnkCb_020c2338 *cb);
void NNS_G2dSetRndCoreOamRegisterFunc(UnkRnd_020c2338 *r, s32 x, s32 y);
void NNS_G2dRndCoreBeginRendering(UnkRnd_020c2338 *r);
void NNS_G2dRndCoreEndRendering(void);
void NNS_G2dRndCoreDrawCellVramTransfer(const void *cell, s32 pal);
void NNS_G2dRndCoreDrawCell(const void *cell);

static inline BOOL UseAffineCache(void) {
    if (currentMtxCachePos_.flag == 0 && firstSRTransformedMtxIdx_.id != 0xfffe) {
        return TRUE;
    }
    return FALSE;
}

static inline UnkMtx_020c2338 *CurMtx(void) {
    if (currentMtxCachePos_.flag) {
        firstSRTransformedMtxIdx_.tx = mtxStack_[currentMtxCachePos_.idx].tx;
        firstSRTransformedMtxIdx_.ty = mtxStack_[currentMtxCachePos_.idx].ty;
        return &mtxI_;
    }
    return &mtxStack_[currentMtxCachePos_.idx];
}

static inline u32 HasPal(const UnkTmp_020c2338 *t) {
    return t->pal != 0xffffffff;
}

static inline void DrawCell(const void *cell, const UnkTmp_020c2338 *t) {
    if (HasPal(t)) {
        NNS_G2dRndCoreDrawCellVramTransfer(cell, t->pal);
    } else {
        NNS_G2dRndCoreDrawCell(cell);
    }
}

static inline UnkAff_020c2338 *GetAffine(void) {
    UnkAff_020c2338 *a = 0;
    if (UseAffineCache()) {
        if (data_021260cc.cache) {
            a = mcRenderState_.tab[mcRenderState_.n];
            if (a == 0) {
                NNSi_G2dMCMStoreCurrentMtxToMtxCache();
                a = &mtxCacheBuffer_[mtxStateStack_[(u16)currentMtxCachePos_.idx].slot];
                mcRenderState_.tab[mcRenderState_.n] = a;
            }
        } else {
            NNSi_G2dMCMStoreCurrentMtxToMtxCache();
            a = &mtxCacheBuffer_[mtxStateStack_[(u16)currentMtxCachePos_.idx].slot];
        }
    }
    return a;
}

static inline void DrawAffine(const void *cell) {
    UnkAff_020c2338 *a = GetAffine();
    NNS_G2dSetRndCoreCurrentMtx2D(CurMtx(), a);
    DrawCell(cell, &firstSRTransformedMtxIdx_);
}

static inline void DrawPlain(UnkRnd_020c2338 *rnd, const void *cell) {
    NNS_G2dSetRndCore3DSoftSpriteZvalue(rnd, fxZStack_[currentMtxCachePos_.idx]);
    NNS_G2dSetRndCoreCurrentMtx3D(CurMtx());
    DrawCell(cell, &firstSRTransformedMtxIdx_);
}

void DrawCellImpl_(const void *cell) {
    UnkRnd_020c2338 *rnd = currentMtxCachePos_.rnd;
    UnkCb_020c2338 *cb = rnd->list;
    if (rnd->flags & 2) {
        if (cb->affine) {
            DrawAffine(cell);
        } else {
            DrawPlain(rnd, cell);
        }
        return;
    }
    while (cb != 0) {
        if (cb->enabled) {
            if (cb->affine) {
                UnkRnd_020c2338 *r = currentMtxCachePos_.rnd;
                r->cur = cb;
                NNS_G2dSetRndCoreSurface(r, cb);
                NNS_G2dSetRndCoreOamRegisterFunc(r, cb->x, cb->y);
                NNS_G2dRndCoreBeginRendering(r);
                DrawAffine(cell);
                currentMtxCachePos_.rnd->cur = 0;
                NNS_G2dRndCoreEndRendering();
            } else {
                UnkRnd_020c2338 *r = currentMtxCachePos_.rnd;
                r->cur = cb;
                NNS_G2dSetRndCoreSurface(r, cb);
                NNS_G2dRndCoreBeginRendering(r);
                DrawPlain(rnd, cell);
                currentMtxCachePos_.rnd->cur = 0;
                NNS_G2dRndCoreEndRendering();
            }
        }
        cb = cb->next;
    }
}

#pragma thumb reset
