#ifndef LIBS_NITROSYSTEM_G2D_G2D_RENDERER_H
#define LIBS_NITROSYSTEM_G2D_G2D_RENDERER_H

#include <nitro/types.h>
#include "base.h"
#include "game/Camera/Camera.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSystem/g2d/g2d_Screen.h"
#include "libs/NitroSystem/g2d/types.h"

typedef struct MCRenderState MCRenderState;
struct UnkStruct_020c4340;
typedef union MtxFx22 MtxFx22;
typedef struct MtxFx32 MtxFx32;
typedef union MtxFx33 MtxFx33;
typedef union MtxFx43 MtxFx43;
typedef union MtxFx44 MtxFx44;
typedef struct MtxStateEntry MtxStateEntry;
typedef struct NNSG2dCellData NNSG2dCellData;
typedef struct NNSG2dPaletteSwapTable NNSG2dPaletteSwapTable;
typedef struct NNSG2dRenderSurface NNSG2dRenderSurface;
typedef struct NNSG2dRendererInstance NNSG2dRendererInstance;
typedef struct NNSG2dRndCore2DMtxCache NNSG2dRndCore2DMtxCache;
typedef struct NNSG2dRndCoreInstance NNSG2dRndCoreInstance;
typedef struct NNSG2dRndCoreSurface NNSG2dRndCoreSurface;
typedef struct NNSG3dGlb NNSG3dGlb;
typedef struct NNSG3dResDict NNSG3dResDict;
typedef struct NNSG3dResDictEntryHeader NNSG3dResDictEntryHeader;
typedef struct NNSG3dResMdlSet NNSG3dResMdlSet;
typedef struct NNSG3dResName NNSG3dResName;
typedef struct ObjAreaParam ObjAreaParam;
typedef struct UnkCache_020c2338 UnkCache_020c2338;
typedef struct UnkCfg_020c2338 UnkCfg_020c2338;
typedef struct UnkOam_020c2174 UnkOam_020c2174;
typedef struct UnkStruct_020c2074 UnkStruct_020c2074;
typedef struct UnkStruct_020c2174 UnkStruct_020c2174;
typedef struct UnkStruct_020c260c UnkStruct_020c260c;
typedef struct VecFx32 VecFx32;
typedef struct W43Mtx22 W43Mtx22;
typedef struct W43Renderer W43Renderer;
typedef struct W43RndCb_NNS_G2dBeginRendering W43RndCb_NNS_G2dBeginRendering;
typedef struct W43RndState W43RndState;
typedef struct W43TmpMtx W43TmpMtx;

#define GX_OAM_ATTR01_SHAPE_SIZE_MASK 0xc000c000  /* shape bits 14-15, size bits 30-31 */
#define GX_OAM_ATTR01_RS_MASK         0x00000300  /* 100 affine, 300 affine double, with flips 10000000 / 20000000 */
#define NNS_G2D_AFFINE_IDX_NOT_REGISTERED 0xffff   /* name ours; value in a fresh cache */
#define NNS_G2D_MTXSTACK_DEPTH 32      /* name ours */
#define NNS_G2D_SRT_MTX_IDX_NONE 0xfffe /* name ours: firstSRTransformedMtxIdx_ when no level has scale or rotation */
#define NNS_G2D_INVALID_CELL_TRANSFER_STATE_HANDLE (-1)
#define NNS_G2D_FONT_SIGNATURE   0x4e465452 /* NFTR; versions 0100, 0101, 0102 */
#define NNS_G2D_BLKSIG_FINF      0x46494e46
#define NNS_G2D_BLKSIG_CGLP      0x43474c50
#define NNS_G2D_BLKSIG_CWDH      0x43574448
#define NNS_G2D_BLKSIG_CMAP      0x434d4150
#define NNS_G2D_GLYPH_INDEX_NOT_FOUND 0xffff
#define NNS_G3D_SIGNATURE_NSBMD 0x30444d42 /* BMD0 */
#define NNS_G3D_SIGNATURE_NSBTX 0x30585442 /* BTX0 */
#define NNS_G3D_SIGNATURE_NSBCA 0x30414342 /* BCA0 */
#define NNS_G3D_SIGNATURE_NSBVA 0x30415642 /* BVA0 */
#define NNS_G3D_SIGNATURE_NSBMA 0x30414d42 /* BMA0 */
#define NNS_G3D_SIGNATURE_NSBTP 0x30505442 /* BTP0 */
#define NNS_G3D_SIGNATURE_NSBTA 0x30415442 /* BTA0 */
#define NNS_G3D_GEDL_DMA_MIN_SIZE 0x100 /* name ours: shorter lists go through NNS_G3dGeBufferOP_N */

typedef enum NNSG2dRendererFlipMode {
    NNS_G2D_RENDERERFLIP_NONE = 0,
    NNS_G2D_RENDERERFLIP_H = 1,
    NNS_G2D_RENDERERFLIP_V = 2
} NNSG2dRendererFlipMode;

typedef enum MtxState {
    MTX_STATE_NONE = 0,
    MTX_STATE_CHANGED = 1,
    MTX_STATE_PUSHED = 2,
    MTX_STATE_STORED = 3
} MtxState;

typedef enum NNSG2dBGSelect {
    NNS_G2D_BGSELECT_MAIN0 = 0,
    NNS_G2D_BGSELECT_MAIN1 = 1,
    NNS_G2D_BGSELECT_MAIN2 = 2,
    NNS_G2D_BGSELECT_MAIN3 = 3,
    NNS_G2D_BGSELECT_SUB0 = 4,
    NNS_G2D_BGSELECT_SUB1 = 5,
    NNS_G2D_BGSELECT_SUB2 = 6,
    NNS_G2D_BGSELECT_SUB3 = 7
} NNSG2dBGSelect;

typedef enum NNSG2dColorMode {
    NNS_G2D_SCREENCOLORMODE_16x16 = 0,
    NNS_G2D_SCREENCOLORMODE_256x1 = 1,
    NNS_G2D_SCREENCOLORMODE_256x16 = 2
} NNSG2dColorMode;

typedef enum NNSG2dScreenFormat {
    NNS_G2D_SCREENFORMAT_TEXT = 0,
    NNS_G2D_SCREENFORMAT_AFFINE = 1,
    NNS_G2D_SCREENFORMAT_AFFINEEXT = 2
} NNSG2dScreenFormat;

typedef enum NNSG2dFontMappingMethod {
    NNS_G2D_MAPMETHOD_DIRECT = 0,
    NNS_G2D_MAPMETHOD_TABLE = 1,
    NNS_G2D_MAPMETHOD_SCAN = 2
} NNSG2dFontMappingMethod;

struct MCRenderState {
    /* 000 */ u16 currentCellIdx;  /* index in the array; nothing linked in this game writes it */
    /* 002 */ u16 pad_002;
    /* 004 */ NNSG2dRndCore2DMtxCache *mtxCaches[256];  /* caches shared by the nodes of a multi cell */
    /* 404 */ BOOL bDrawMC;  /* never set here: multi cell drawing is not linked */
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

struct MtxStateEntry {
    /* 000 */ u16 mtxCacheIdx;  /* index in mtxCacheBuffer_ */
    /* 002 */ u16 groupID;  /* levels with one id share a cache */
    /* 004 */ u16 state;  /* MtxState */
    /* 006 */ u16 pad_06;
};

struct NNSG2dPaletteSwapTable {
    /* 000 */ u16 paletteIndex[16];
};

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

struct NNSG3dGlb {
    /* 000 */ u32 cmd0;  /* 17101610: mtx mode, load 4x4, mtx mode, load 4x3 */
    /* 004 */ u32 mtxmode_proj;  /* 0 */
    /* 008 */ MtxFx44 projMtx;
    /* 048 */ u32 mtxmode_posvec;  /* 2 */
    /* 04c */ MtxFx43 cameraMtx;  /* written by MTX_LookAt in 02049398 */
    /* 07c */ u32 cmd1;  /* 32323232: light vector x 4 */
    /* 080 */ u32 lightVec[4];
    /* 090 */ u32 cmd2;  /* 60293130: diffuse/ambient, specular/emission, polygon attribute, view port */
    /* 094 */ u32 prmMatColor0;
    /* 098 */ u32 prmMatColor1;
    /* 09c */ u32 prmPolygonAttr;
    /* 0a0 */ u32 prmViewPort;  /* x1 | y1 << 8 | x2 << 16 | y2 << 24 */
    /* 0a4 */ u32 cmd3;  /* 33333333: light color x 4 */
    /* 0a8 */ u32 lightColor[4];
    /* 0b8 */ u32 cmd4;  /* 002a1b19: mult 4x3, scale, texture image parameter */
    /* 0bc */ MtxFx33 prmBaseRot;
    /* 0e0 */ VecFx32 prmBaseTrans;
    /* 0ec */ VecFx32 prmBaseScale;
    /* 0f8 */ u32 prmTexImage;
    /* 0fc */ u32 flag;  /* validity bits of the matrices below; 02049398 clears e8 after it changed the camera */
    /* 100 */ MtxFx43 invCameraMtx;  /* 100..18f named after the users in the reference assembly */
    /* 130 */ MtxFx43 srtCameraMtx;
    /* 160 */ MtxFx43 invSrtCameraMtx;
    /* 190 */ u8 unk_190[0xb0];  /* size of one 4x3 and two 4x4 matrices; not accessed */
    /* 240 */ VecFx32 camPos;
    /* 24c */ VecFx32 camUp;
    /* 258 */ VecFx32 camTarget;
};

struct NNSG3dResDictEntryHeader {
    /* 000 */ u16 sizeUnit;
    /* 002 */ u16 ofsName;
    /* 004 */ u8 data[4];
};

struct NNSG3dResMdlSet {
    /* 000 */ u32 header[2];  /* block kind and size */
    /* 008 */ NNSG3dResDict dict;  /* data: u32 offset of NNSG3dResMdl */
};

struct NNSG3dResName {
    /* 000 */ union { u32 val[4]; char name[16]; };
};

struct ObjAreaParam {
    /* 000 */ int w;
    /* 004 */ int h;
    /* 008 */ int log2W;
    /* 00c */ int log2H;
};

typedef void (*NNSG2dOamSoftEmuSpriteParamCorrectFunc)(fx32 *u0, fx32 *v0, fx32 *u1, fx32 *v1, BOOL bFlipH, BOOL bFlipV);

typedef u8 BGModeRow[8];

struct UnkStruct_020c260c {
    u8 pad0[0x30];
    void *cell;
    u32 unk34;
    u32 pal;
    u32 unk3c;
    s32 sx;
    s32 sy;
    s16 x;
    s16 y;
    u16 rot;
    u16 flags;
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

struct W43Mtx22 {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 tx;
    s32 ty;
};

struct W43RndCb_NNS_G2dBeginRendering {
    u8 pad0[0x34];
    BOOL (*begin)(u32 p, W43Mtx22 *m, struct W43RndCb_NNS_G2dBeginRendering *cb);
    void (*end)(void *r, struct W43RndCb_NNS_G2dBeginRendering *cb, u32 p, W43Mtx22 *m);
    void (*draw)(void *r, struct W43RndCb_NNS_G2dBeginRendering *cb, u32 p, W43Mtx22 *m);
};

struct W43Renderer {
    u8 pad0[0x74];
    W43RndCb_NNS_G2dBeginRendering *cb;
};

struct W43RndState {
    u16 stackTop;
    u16 count;
    u32 flag;
    W43Renderer *rnd;
    u32 idx;
};

struct W43TmpMtx {
    u8 pad0[0x18];
    s32 tx;
    s32 ty;
};

struct UnkStruct_020c2074 {
    u8 pad0[0x30];
    BOOL drawn;
};

struct UnkOam_020c2174 {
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
};

struct UnkStruct_020c2174 {
    u8 pad0[0x38];
    UnkOam_020c2174 oam;
};

#ifdef __cplusplus
extern "C" {
#endif

extern W43TmpMtx firstSRTransformedMtxIdx_;
extern MtxFx32 mtxI_;
extern u16 currentMtxCachePos_;
extern u16 groupID_;
extern u32 bDonotUseSRTransform;
extern void *pCurrentInstance_;
extern u32 stackPos_;
extern u32 fxZStack_[];
extern MtxStateEntry mtxStateStack_[];
extern MtxFx32 mtxStack_[];
extern u8 data_021252dc[];
extern u8 data_021252e0[];
extern MtxFx32 mtxStackFor2DHW_[];
extern NNSG2dRndCore2DMtxCache mtxCacheBuffer_[];
extern UnkCache_020c2338 mcRenderState_;
extern UnkCfg_020c2338 data_021260cc;

void NNSi_G2dIdentity(void);
void NNSi_G2dMCMStoreCurrentMtxToMtxCache(void);
void RndCoreCBFuncBeforeCell_(UnkStruct_020c2074 *o, u32 p);
void RndCoreCBFuncAfterCell_(void *o, u32 p);
void RndCoreCBFuncBeforeOBJ_(UnkStruct_020c2174 *o, u32 p1, u32 p2);
void RndCoreCBFuncAfterOBJ_(s32 p0, s32 p1, s32 p2);
void DrawCellImpl_(const void *cell);
void DrawCellAnimationImpl_(UnkStruct_020c260c *o);
void NNS_G2dInitRenderer(NNSG2dRendererInstance *o);
void NNS_G2dAddRendererTargetSurface(u8 *p0, u8 *p1);
void NNS_G2dInitRenderSurface(u8 *p0);
void NNS_G2dBeginRendering(W43Renderer *r);
void NNS_G2dEndRendering(void);
void NNS_G2dDrawCell(s32 p0);
void NNS_G2dDrawCellAnimation(s32 p0);
void NNS_G2dPushMtx(void);
void NNS_G2dPopMtx(void);
void NNS_G2dTranslate(s32 x, s32 y, u32 z);
void NNS_G2dSetTrans(s32 tx, s32 ty, u32 z);
void NNS_G2dScale(s32 sx, s32 sy, s32 sz);
void NNS_G2dRotZ(s32 sinv, s32 cosv);
void NNS_G2dSetRendererFlipMode(struct UnkStruct_020c4340 *o, BOOL a, BOOL b);
void NNS_G2dSetRendererPaletteTbl(u8 *p0, s32 p1);
s32 NNS_G2dGetRendererPaletteTbl(u8 *p0);
void NNS_G2dResetRendererPaletteTbl(u8 *p0);
void NNS_G2dSetRendererImageProxy(u8 *p0, s32 p1, s32 p2);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_G2D_G2D_RENDERER_H */
