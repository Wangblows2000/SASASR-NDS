#ifndef LIBS_NITROSYSTEM_G2D_G2D_IMAGE_H
#define LIBS_NITROSYSTEM_G2D_G2D_IMAGE_H

#include <nitro/types.h>
#include "base.h"

typedef struct NNSG2dCharacterData NNSG2dCharacterData;
typedef struct NNSG2dImageAttr NNSG2dImageAttr;
typedef struct NNSG2dImagePaletteProxy NNSG2dImagePaletteProxy;
typedef struct NNSG2dImageProxy NNSG2dImageProxy;
typedef struct NNSG2dVRamLocation NNSG2dVRamLocation;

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

typedef int GXOBJVRamModeChar;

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

struct NNSG2dCharacterData {
    /* 000 */ u16 H;  /* in characters (1, 2, 4 .. 20) for 2D mapping, else copied to sizeT unchanged */
    /* 002 */ u16 W;
    /* 004 */ GXTexFmt pixelFmt;  /* 3 = 16 colours, 4 = 256 colours */
    /* 008 */ GXOBJVRamModeChar mapingType;  /* ored into DISPCNT bits 4 and 20..21; 0 = 2D */
    /* 00c */ u32 characterFmt;  /* not read here */
    /* 010 */ u32 szByte;
    /* 014 */ void *pRawData;
};

struct NNSG2dImagePaletteProxy {
    /* 000 */ GXTexFmt fmt;
    /* 004 */ BOOL bExtendedPlt;
    /* 008 */ NNSG2dVRamLocation vramLocation;
};

#ifdef __cplusplus
extern "C" {
#endif

void NNS_G2dInitImageProxy(s32 *p);
void NNS_G2dSetImageLocation(s32 p0, s32 p1, s32 p2);
s32 NNS_G2dGetImageLocation(s32 p0, s32 p1);
s32 NNS_G2dIsImageReadyToUse(s32 p0, s32 p1);
void NNS_G2dInitImagePaletteProxy(NNSG2dImagePaletteProxy *p);
s32 NNS_G2dGetImagePaletteLocation(s32 p0, s32 p1);
s32 NNS_G2dIsImagePaletteReadyToUse(s32 p0, s32 p1);
void NNS_G2dLoadImage1DMapping(NNSG2dCharacterData *img, u32 addr, u32 type, NNSG2dImageProxy *proxy);
void NNS_G2dLoadImage2DMapping(NNSG2dCharacterData *img, u32 addr, u32 type, NNSG2dImageProxy *proxy);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_G2D_G2D_IMAGE_H */
