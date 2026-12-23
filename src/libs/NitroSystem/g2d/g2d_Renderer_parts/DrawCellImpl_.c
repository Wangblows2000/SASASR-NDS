#include <nitro/types.h>
#include "base.h"

typedef struct GXOamAttr GXOamAttr;
typedef union MtxFx22 MtxFx22;
typedef struct MtxFx32 MtxFx32;
typedef union MtxFx43 MtxFx43;
typedef struct MtxStateEntry MtxStateEntry;
typedef struct NNSG2dCellData NNSG2dCellData;
typedef struct NNSG2dCellOAMAttrData NNSG2dCellOAMAttrData;
typedef struct NNSG2dImageAttr NNSG2dImageAttr;
typedef struct NNSG2dImagePaletteProxy NNSG2dImagePaletteProxy;
typedef struct NNSG2dImageProxy NNSG2dImageProxy;
typedef struct NNSG2dPaletteSwapTable NNSG2dPaletteSwapTable;
typedef struct NNSG2dRenderSurface NNSG2dRenderSurface;
typedef struct NNSG2dRendererInstance NNSG2dRendererInstance;
typedef struct NNSG2dRndCore2DMtxCache NNSG2dRndCore2DMtxCache;
typedef struct NNSG2dRndCoreInstance NNSG2dRndCoreInstance;
typedef struct NNSG2dRndCoreSurface NNSG2dRndCoreSurface;
typedef struct NNSG2dVRamLocation NNSG2dVRamLocation;
typedef struct NNSG2dViewRect NNSG2dViewRect;
typedef struct UnkCache_020c2338 UnkCache_020c2338;
typedef struct UnkCfg_020c2338 UnkCfg_020c2338;
typedef struct UnkState_020c2338 UnkState_020c2338;
typedef struct UnkTmp_020c2338 UnkTmp_020c2338;

typedef enum GXTexFmt {
    GX_TEXFMT_NONE = 0,
    GX_TEXFMT_A3I5 = 1,
    GX_TEXFMT_PLTT4 = 2,
    GX_TEXFMT_PLTT16 = 3,
    GX_TEXFMT_PLTT256 = 4,
    GX_TEXFMT_COMP4x4 = 5,
    GX_TEXFMT_A5I3 = 6,
    GX_TEXFMT_DIRECT = 7
} GXTexFmt;

typedef enum NNSG2dSurfaceType {
    NNS_G2D_SURFACETYPE_MAIN3D = 0,
    NNS_G2D_SURFACETYPE_MAIN2D = 1,
    NNS_G2D_SURFACETYPE_SUB2D = 2,
    NNS_G2D_SURFACETYPE_MAX = 3
} NNSG2dSurfaceType;

typedef enum NNSG2dRendererAffineOverwriteMode {
    NNS_G2D_RND_AFFINE_OVERWRITE_NONE = 0,
    NNS_G2D_RND_AFFINE_OVERWRITE_NORMAL = 1,
    NNS_G2D_RND_AFFINE_OVERWRITE_DOUBLE = 2
} NNSG2dRendererAffineOverwriteMode;

typedef int GXOBJVRamModeChar;

typedef s32 fx32;

struct NNSG2dVRamLocation {
    /* 000 */ u32 baseAddrOfVram[3];
};

struct NNSG2dImageAttr {
    /* 000 */ u32 sizeS;  /* GXTexSizeS: log2(W) for 2D mapping, else W as stored */
    /* 004 */ u32 sizeT;
    /* 008 */ GXTexFmt fmt;
    /* 00c */ BOOL bExtendedPlt;  /* set to 0 */
    /* 010 */ u32 plttUse;  /* GXTexPlttColor0, set to 1 = colour 0 transparent */
    /* 014 */ GXOBJVRamModeChar mappingType;
};

struct NNSG2dImageProxy {
    /* 000 */ NNSG2dVRamLocation vramLocation;
    /* 00c */ NNSG2dImageAttr attr;
};

struct GXOamAttr {
    /* 000 */ u32 attr01;
    /* 004 */ u16 attr2;
    /* 006 */ u16 attr3;
};

union MtxFx22 {
    /* 000 */ struct { fx32 _00, _01, _10, _11; };
    /* 000 */ fx32 m[2][2];
    /* 000 */ fx32 a[4];
};

struct MtxFx32 {
    /* 000 */ fx32 _00;
    /* 004 */ fx32 _01;
    /* 008 */ fx32 _10;
    /* 00c */ fx32 _11;
    /* 010 */ fx32 _20;
    /* 014 */ fx32 _21;
};

union MtxFx43 {
    /* 000 */ struct { fx32 _00, _01, _02, _10, _11, _12, _20, _21, _22, _30, _31, _32; };
    /* 000 */ fx32 m[4][3];
    /* 000 */ fx32 a[12];
};

struct MtxStateEntry {
    /* 000 */ u16 mtxCacheIdx;  /* index in mtxCacheBuffer_ */
    /* 002 */ u16 groupID;  /* levels with one id share a cache */
    /* 004 */ u16 state;  /* MtxState */
    /* 006 */ u16 pad_06;
};

struct NNSG2dCellData {
    /* 000 */ u16 numOAMAttrs;
    /* 002 */ u16 cellAttr;
    /* 004 */ NNSG2dCellOAMAttrData *pOamAttrArray;
};

struct NNSG2dCellOAMAttrData {
    /* 000 */ u16 attr0;
    /* 002 */ u16 attr1;
    /* 004 */ u16 attr2;
};

struct NNSG2dImagePaletteProxy {
    /* 000 */ GXTexFmt fmt;
    /* 004 */ BOOL bExtendedPlt;
    /* 008 */ NNSG2dVRamLocation vramLocation;
};

struct NNSG2dPaletteSwapTable {
    /* 000 */ u16 paletteIndex[16];
};

struct NNSG2dViewRect {
    /* 000 */ fx32 posX;  /* subtracted from every OBJ position */
    /* 004 */ fx32 posY;
    /* 008 */ fx32 sizeX;  /* 256.0; not read in this segment */
    /* 00c */ fx32 sizeY;  /* 192.0 */
};

typedef void (*NNSG2dRndCoreDrawCellCallBack)(struct NNSG2dRndCoreInstance *core, const NNSG2dCellData *cell);

typedef void (*NNSG2dRndCoreDrawOamCallBack)(struct NNSG2dRndCoreInstance *core, const NNSG2dCellData *cell, u16 oamIdx);

struct NNSG2dRndCoreSurface {
    /* 000 */ NNSG2dViewRect viewRect;
    /* 010 */ BOOL bActive;  /* 1 after init */
    /* 014 */ NNSG2dSurfaceType type;  /* also the index for the VRAM location of image and palette proxy */
    /* 018 */ NNSG2dRndCoreDrawCellCallBack pBeforeDrawCellBackFunc;
    /* 01c */ NNSG2dRndCoreDrawCellCallBack pAfterDrawCellBackFunc;
    /* 020 */ NNSG2dRndCoreDrawOamCallBack pBeforeDrawOamBackFunc;
    /* 024 */ NNSG2dRndCoreDrawOamCallBack pAfterDrawOamBackFunc;
};

typedef BOOL (*NNSG2dOamRegisterFunction)(const GXOamAttr *oam, u16 affineIndex, BOOL doubleAffine);

typedef u16 (*NNSG2dAffineRegisterFuncPtr)(const MtxFx22 *mtx);

typedef BOOL (*NNSG2dRndCellCullingFunction)(const NNSG2dCellData *cell, const MtxFx32 *mtx, const struct NNSG2dRenderSurface *surface);

typedef void (*NNSG2dRndDrawCellCallBack)(struct NNSG2dRendererInstance *rnd, struct NNSG2dRenderSurface *surface, const NNSG2dCellData *cell, const MtxFx32 *mtx);

typedef void (*NNSG2dRndDrawOamCallBack)(struct NNSG2dRendererInstance *rnd, struct NNSG2dRenderSurface *surface, const NNSG2dCellData *cell, u16 oamIdx, const MtxFx32 *mtx);

struct NNSG2dRenderSurface {
    /* 000 */ NNSG2dRndCoreSurface coreSurface;
    /* 028 */ NNSG2dOamRegisterFunction pFuncOamRegister;  /* copied to the core before each cell */
    /* 02c */ NNSG2dAffineRegisterFuncPtr pFuncOamAffineRegister;
    /* 030 */ struct NNSG2dRenderSurface *pNextSurface;
    /* 034 */ NNSG2dRndCellCullingFunction pFuncVisibilityCulling;  /* "begin" in the sources */
    /* 038 */ NNSG2dRndDrawCellCallBack pBeforeDrawCellBackFunc;  /* "end" in the sources */
    /* 03c */ NNSG2dRndDrawCellCallBack pAfterDrawCellBackFunc;  /* "draw" in the sources */
    /* 040 */ NNSG2dRndDrawOamCallBack pBeforeDrawOamBackFunc;
    /* 044 */ NNSG2dRndDrawOamCallBack pAfterDrawOamBackFunc;
};

struct NNSG2dRndCoreInstance {
    /* 000 */ NNSG2dRndCoreSurface *pCurrentTargetSurface;
    /* 004 */ NNSG2dRendererAffineOverwriteMode affineOverwriteMode;
    /* 008 */ const NNSG2dImageProxy *pImgProxy;
    /* 00c */ const NNSG2dImagePaletteProxy *pPltProxy;
    /* 010 */ u32 curr2DSurfCharBase;  /* 2D: VRAM location >> (mapping shift + 5), added to the character number */
    /* 014 */ u32 curr3DSurfTexBase;  /* 3D: texture VRAM address */
    /* 018 */ u32 curr3DSurfPlttBase;  /* 3D: texture palette address */
    /* 01c */ NNSG2dOamRegisterFunction pFuncOamRegister;
    /* 020 */ NNSG2dAffineRegisterFuncPtr pFuncOamAffineRegister;
    /* 024 */ u32 flipFlag;  /* NNSG2dRendererFlipMode bits; switches the affine transform off when not 0 */
    /* 028 */ NNSG2dRndCore2DMtxCache *pCurrentMtxCache;  /* NULL = no scale or rotation */
    /* 02c */ const MtxFx32 *pCurrentMtx;  /* NULL = mtxIdentity_ */
    /* 030 */ BOOL bDrawEnable;  /* set before each cell and OBJ, a callback clears it to skip the item */
    /* 034 */ fx32 zFor3DSoftSprite;
    /* 038 */ GXOamAttr currentOam;  /* OBJ in work; callbacks may change it */
    /* 040 */ MtxFx43 mtxFor3DSoftSprite;  /* 30 */
};

struct NNSG2dRendererInstance {
    /* 000 */ NNSG2dRndCoreInstance rendererCore;
    /* 070 */ NNSG2dRenderSurface *pTargetSurfaceList;
    /* 074 */ NNSG2dRenderSurface *pCurrentSurface;  /* set while DrawCellImpl_ draws to it */
    /* 078 */ const NNSG2dPaletteSwapTable *pPaletteTbl;  /* NULL = none */
    /* 07c */ u32 opzHint;  /* cleared by NNS_G2dEndRendering */
    /* 080 */ fx32 spriteZoffsetStep;  /* not 0: automatic z offset for software sprites with this step */
    /* 084 */ u32 overwriteEnableFlag;
    /* 088 */ u16 overwritePriority;
    /* 08a */ u16 overwritePlttNo;
    /* 08c */ u32 overwriteObjMode;  /* GXOamMode; the sprite code sets 1 = translucent */
    /* 090 */ BOOL overwriteMosaicFlag;
    /* 094 */ u16 overwritePlttNoOffset;
    /* 096 */ u16 pad_96;
};

struct NNSG2dRndCore2DMtxCache {
    /* 000 */ MtxFx22 m22;  /* inverse scale and rotation for the 2D hardware */
    /* 010 */ u16 affineIndex[4][2];  /* [flipV << 1 | flipH][surface type - 1] */
};

struct UnkState_020c2338 {
    u32 unk0;
    u32 flag;
    NNSG2dRendererInstance *rnd;
    u32 idx;
};

struct UnkTmp_020c2338 {
    u16 id;
    u16 pad2;
    u32 pal;
    u8 pad8[0x10];
    s32 tx;
    s32 ty;
};

struct UnkCache_020c2338 {
    u16 n;
    u16 pad2;
    NNSG2dRndCore2DMtxCache *tab[1];
};

struct UnkCfg_020c2338 {
    u32 unk0;
    u32 cache;
};

#pragma thumb on

extern UnkState_020c2338 currentMtxCachePos_;
extern UnkTmp_020c2338 firstSRTransformedMtxIdx_;
extern UnkCfg_020c2338 data_021260cc;
extern UnkCache_020c2338 mcRenderState_;
extern NNSG2dRndCore2DMtxCache mtxCacheBuffer_[];
extern MtxStateEntry mtxStateStack_[];
extern MtxFx32 mtxStack_[];
extern MtxFx32 mtxI_;
extern u32 fxZStack_[];

void NNSi_G2dMCMStoreCurrentMtxToMtxCache(void);
void NNS_G2dSetRndCoreCurrentMtx2D(const MtxFx32 *m, NNSG2dRndCore2DMtxCache *a);
void NNS_G2dSetRndCoreCurrentMtx3D(const MtxFx32 *m);
void NNS_G2dSetRndCore3DSoftSpriteZvalue(NNSG2dRendererInstance *r, u32 v);
void NNS_G2dSetRndCoreSurface(NNSG2dRendererInstance *r, NNSG2dRendererInstance *cb);
void NNS_G2dSetRndCoreOamRegisterFunc(NNSG2dRendererInstance *r, s32 x, s32 y);
void NNS_G2dRndCoreBeginRendering(NNSG2dRendererInstance *r);
void NNS_G2dRndCoreEndRendering(void);
void NNS_G2dRndCoreDrawCellVramTransfer(const void *cell, s32 pal);
void NNS_G2dRndCoreDrawCell(const void *cell);

static inline BOOL UseAffineCache(void) {
    if (currentMtxCachePos_.flag == 0 && firstSRTransformedMtxIdx_.id != 0xfffe) {
        return TRUE;
    }
    return FALSE;
}

static inline MtxFx32 *CurMtx(void) {
    if (currentMtxCachePos_.flag) {
        firstSRTransformedMtxIdx_.tx = mtxStack_[currentMtxCachePos_.idx]._20;
        firstSRTransformedMtxIdx_.ty = mtxStack_[currentMtxCachePos_.idx]._21;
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

static inline NNSG2dRndCore2DMtxCache *GetAffine(void) {
    NNSG2dRndCore2DMtxCache *a = 0;
    if (UseAffineCache()) {
        if (data_021260cc.cache) {
            a = mcRenderState_.tab[mcRenderState_.n];
            if (a == 0) {
                NNSi_G2dMCMStoreCurrentMtxToMtxCache();
                a = &mtxCacheBuffer_[mtxStateStack_[(u16)currentMtxCachePos_.idx].mtxCacheIdx];
                mcRenderState_.tab[mcRenderState_.n] = a;
            }
        } else {
            NNSi_G2dMCMStoreCurrentMtxToMtxCache();
            a = &mtxCacheBuffer_[mtxStateStack_[(u16)currentMtxCachePos_.idx].mtxCacheIdx];
        }
    }
    return a;
}

static inline void DrawAffine(const void *cell) {
    NNSG2dRndCore2DMtxCache *a = GetAffine();
    NNS_G2dSetRndCoreCurrentMtx2D(CurMtx(), a);
    DrawCell(cell, &firstSRTransformedMtxIdx_);
}

static inline void DrawPlain(NNSG2dRendererInstance *rnd, const void *cell) {
    NNS_G2dSetRndCore3DSoftSpriteZvalue(rnd, fxZStack_[currentMtxCachePos_.idx]);
    NNS_G2dSetRndCoreCurrentMtx3D(CurMtx());
    DrawCell(cell, &firstSRTransformedMtxIdx_);
}

void DrawCellImpl_(const void *cell) {
    NNSG2dRendererInstance *rnd = currentMtxCachePos_.rnd;
    NNSG2dRendererInstance *cb = (NNSG2dRendererInstance *)rnd->pTargetSurfaceList;
    if (rnd->opzHint & 2) {
        if (cb->rendererCore.curr3DSurfTexBase) {
            DrawAffine(cell);
        } else {
            DrawPlain(rnd, cell);
        }
        return;
    }
    while (cb != 0) {
        if (cb->rendererCore.curr2DSurfCharBase) {
            if (cb->rendererCore.curr3DSurfTexBase) {
                NNSG2dRendererInstance *r = currentMtxCachePos_.rnd;
                r->pCurrentSurface = (NNSG2dRenderSurface *)cb;
                NNS_G2dSetRndCoreSurface(r, cb);
                NNS_G2dSetRndCoreOamRegisterFunc(r, (s32)cb->rendererCore.pCurrentMtxCache, (s32)cb->rendererCore.pCurrentMtx);
                NNS_G2dRndCoreBeginRendering(r);
                DrawAffine(cell);
                currentMtxCachePos_.rnd->pCurrentSurface = 0;
                NNS_G2dRndCoreEndRendering();
            } else {
                NNSG2dRendererInstance *r = currentMtxCachePos_.rnd;
                r->pCurrentSurface = (NNSG2dRenderSurface *)cb;
                NNS_G2dSetRndCoreSurface(r, cb);
                NNS_G2dRndCoreBeginRendering(r);
                DrawPlain(rnd, cell);
                currentMtxCachePos_.rnd->pCurrentSurface = 0;
                NNS_G2dRndCoreEndRendering();
            }
        }
        cb = (NNSG2dRendererInstance *)cb->rendererCore.bDrawEnable;
    }
}

#pragma thumb reset
