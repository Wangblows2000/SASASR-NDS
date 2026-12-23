#ifndef LIBS_NITROSYSTEM_G2D_G2D_RENDERERCORE_H
#define LIBS_NITROSYSTEM_G2D_G2D_RENDERERCORE_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSystem/g2d/g2d_Image.h"

typedef struct BGSizeEntry BGSizeEntry;
typedef struct Mtx22_020c3b8c Mtx22_020c3b8c;
typedef struct MtxFx32 MtxFx32;
typedef struct NNSG2dCellData NNSG2dCellData;
typedef struct NNSG2dCellOAMAttrData NNSG2dCellOAMAttrData;
typedef struct NNSG2dCellTransferState NNSG2dCellTransferState;
typedef struct NNSG2dRendererInstance NNSG2dRendererInstance;
typedef struct NNSG2dRndCoreInstance NNSG2dRndCoreInstance;
typedef struct NNSG2dRndCoreSurface NNSG2dRndCoreSurface;
typedef struct NNSG2dTextRect NNSG2dTextRect;
typedef struct NNSG2dVRamLocation NNSG2dVRamLocation;
typedef struct UnkCell_020c3dc4 UnkCell_020c3dc4;
typedef struct UnkCell_020c422c UnkCell_020c422c;
typedef struct UnkMtx_020c3dc4 UnkMtx_020c3dc4;
typedef union UnkOam_020c409c UnkOam_020c409c;
typedef struct UnkStruct_020c4340 UnkStruct_020c4340;
typedef struct UnkVec2_020c3dc4 UnkVec2_020c3dc4;
typedef struct UnkView_020c3dc4 UnkView_020c3dc4;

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

struct NNSG2dCellTransferState {
    /* 000 */ NNSG2dVRamLocation dstVramLocation;
    /* 00c */ u32 szDst;
    /* 010 */ const void *pSrcNCGR;
    /* 014 */ const void *pSrcNCBR;
    /* 018 */ u32 szSrcData;
    /* 01c */ BOOL bActive;
    /* 020 */ u32 bDrawn;  /* bit (1 << surface type) set when the cell was drawn */
    /* 024 */ u32 bTransferRequested;  /* bits by surface type, -1 on request */
    /* 028 */ u32 srcOffset;
    /* 02c */ u32 szByte;
};

struct Mtx22_020c3b8c {
    fx32 _00;
    fx32 _01;
    fx32 _10;
    fx32 _11;
};

struct UnkCell_020c3dc4 {
    u16 n;
    u16 pad;
    BGSizeEntry *oams;
};

struct UnkVec2_020c3dc4 {
    s32 x;
    s32 y;
};

struct UnkMtx_020c3dc4 {
    s32 _00;
    s32 _01;
    s32 _10;
    s32 _11;
};

struct UnkView_020c3dc4 {
    UnkMtx_020c3dc4 m;
    UnkVec2_020c3dc4 pos;
};

struct UnkCell_020c422c {
    u16 n;
    u16 pad;
    BGSizeEntry *oams;
};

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

struct UnkStruct_020c4340 {
    u8 pad0[0x24];
    u32 flags;
};

#ifdef __cplusplus
extern "C" {
#endif

extern const u16 NNSi_objSizeHTbl[3][4];
extern const u16 NNSi_objSizeWTbl[3][4];
extern UnkView_020c3dc4 mtxIdentity_;
extern NNSG2dRndCoreInstance *pTheInstance_;

void DoAffineTransforme_(Mtx22_020c3b8c *m, u32 *oam, NNSG2dTextRect *pos);
void DrawCellToSurface2D_(NNSG2dRndCoreSurface *cbs, const UnkCell_020c3dc4 *cell);
void DrawOamToSurface3D_(UnkOam_020c409c *oam);
void DrawCellToSurface3D_(const NNSG2dRndCoreSurface *cbs, const UnkCell_020c422c *cell);
void NNS_G2dInitRndCore(u8 *p0);
void NNS_G2dSetRndCoreImageProxy(u8 *p0, s32 p1, s32 p2);
void NNS_G2dSetRndCoreOamRegisterFunc(u8 *p0, s32 p1, s32 p2);
void NNS_G2dSetRndCoreCurrentMtx3D(const MtxFx32 *mtx);
void NNS_G2dSetRndCoreCurrentMtx2D(s32 p0, s32 p1);
void NNS_G2dSetRndCore3DSoftSpriteZvalue(u8 *p0, s32 p1);
void NNS_G2dSetRndCoreSurface(u8 *p0, s32 p1);
BOOL NNS_G2dIsRndCoreFlipH(NNSG2dRndCoreInstance *p);
s32 NNS_G2dIsRndCoreFlipV(u8 *p0);
void NNS_G2dSetRndCoreFlipMode(UnkStruct_020c4340 *o, BOOL a, BOOL b);
void NNS_G2dRndCoreBeginRendering(NNSG2dRendererInstance *r);
void NNS_G2dRndCoreEndRendering(void);
void NNS_G2dRndCoreDrawCell(const void *cell);
void NNS_G2dRndCoreDrawCellVramTransfer(const void *cell, s32 handle);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_G2D_G2D_RENDERERCORE_H */
