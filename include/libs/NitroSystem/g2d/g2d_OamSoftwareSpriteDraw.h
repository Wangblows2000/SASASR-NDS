#ifndef LIBS_NITROSYSTEM_G2D_G2D_OAMSOFTWARESPRITEDRAW_H
#define LIBS_NITROSYSTEM_G2D_G2D_OAMSOFTWARESPRITEDRAW_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct NNSiG2dSpriteParams NNSiG2dSpriteParams;
typedef struct UnkImage_020c2e50 UnkImage_020c2e50;
typedef union UnkOam_020c2e50 UnkOam_020c2e50;
typedef struct UnkStruct_021260e0_NNS_G2dDrawOneOam3DDirectWithPosFast UnkStruct_021260e0_NNS_G2dDrawOneOam3DDirectWithPosFast;

struct NNSiG2dSpriteParams {
    /* 000 */ fx32 u0;
    /* 004 */ fx32 v0;
    /* 008 */ fx32 u1;
    /* 00c */ fx32 v1;
    /* 010 */ s32 width;  /* pixels */
    /* 014 */ s32 height;
};

struct UnkImage_020c2e50 {
    s32 sizeS;
    s32 sizeT;
    s32 fmt;
    s32 extPltt;
    s32 plttUse;
    s32 mapping;
};

union UnkOam_020c2e50 {
    u32 w[2];
    struct {
        u32 y : 8;
        u32 rsMode : 2;
        u32 objMode : 2;
        u32 mosaic : 1;
        u32 colorMode : 1;
        u32 shape : 2;
        u32 x : 9;
        u32 rsParam : 3;
        u32 hflip : 1;
        u32 vflip : 1;
        u32 size : 2;
        u32 charName : 10;
        u32 priority : 2;
        u32 cParam : 4;
        u32 affine : 16;
    } f;
};

struct UnkStruct_021260e0_NNS_G2dDrawOneOam3DDirectWithPosFast {
    u8 pad0[4];
    s32 zOffset;
    s32 enable;
};

#ifdef __cplusplus
extern "C" {
#endif

extern const s32 pltFmtTbl_g2d_OamSoftwareSpriteDraw[2];
extern const s32 texSize_g2d_OamSoftwareSpriteDraw[];
extern const s32 gxTexSizeSTbl[3][4];
extern const s32 gxTexSizeTTbl[3][4];
extern u8 zOffsetStep_[];
extern UnkStruct_021260e0_NNS_G2dDrawOneOam3DDirectWithPosFast s_pUVFlipCorrectFunc;

void CalcSpriteParams_(const UnkOam_020c2e50 *oam, const UnkImage_020c2e50 *img, u32 texAddr, u32 plttAddr, NNSiG2dSpriteParams *out);
void NNSi_G2dSetOamSoftEmuAutoZOffsetFlag(s32 p0);
void NNSi_G2dResetOamSoftEmuAutoZOffset(void);
void NNSi_G2dSetOamSoftEmuAutoZOffsetStep(s32 p0);
s32 NNSi_G2dGetOamSoftEmuAutoZOffsetStep(void);
void NNS_G2dDrawOneOam3DDirectWithPosFast(s32 x, s32 y, s32 z, const u32 *oam, s32 a, s32 b, s32 c);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_G2D_G2D_OAMSOFTWARESPRITEDRAW_H */
