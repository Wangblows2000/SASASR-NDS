#ifndef LIBS_NITROSYSTEM_G2D_TYPES_H
#define LIBS_NITROSYSTEM_G2D_TYPES_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct GXOamAttr GXOamAttr;
typedef union MtxFx22 MtxFx22;
typedef struct MtxFx32 MtxFx32;
typedef union MtxFx43 MtxFx43;
typedef struct NNSG2dCellData NNSG2dCellData;
typedef struct NNSG2dCharWidths NNSG2dCharWidths;
typedef struct NNSG2dImagePaletteProxy NNSG2dImagePaletteProxy;
typedef struct NNSG2dImageProxy NNSG2dImageProxy;
typedef struct NNSG2dRndCore2DMtxCache NNSG2dRndCore2DMtxCache;
typedef struct NNSG2dRndCoreInstance NNSG2dRndCoreInstance;
typedef struct NNSG2dRndCoreSurface NNSG2dRndCoreSurface;
typedef struct NNSG2dTextRect NNSG2dTextRect;
typedef struct NNSG2dViewRect NNSG2dViewRect;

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

struct GXOamAttr {
    /* 000 */ u32 attr01;
    /* 004 */ u16 attr2;
    /* 006 */ u16 attr3;
};

union MtxFx43 {
    /* 000 */ struct { fx32 _00, _01, _02, _10, _11, _12, _20, _21, _22, _30, _31, _32; };
    /* 000 */ fx32 m[4][3];
    /* 000 */ fx32 a[12];
};

struct NNSG2dCharWidths {
    /* 000 */ s8 left;  /* space before the glyph */
    /* 001 */ u8 glyphWidth;
    /* 002 */ s8 charWidth;  /* advance */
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

struct NNSG2dTextRect {
    /* 000 */ int width;
    /* 004 */ int height;
};

typedef u16 (*W43GetCharFn)(const void **str);

#endif /* LIBS_NITROSYSTEM_G2D_TYPES_H */
