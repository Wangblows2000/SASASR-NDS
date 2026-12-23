#ifndef LIBS_NITROSYSTEM_G2D_G2D_OAM_H
#define LIBS_NITROSYSTEM_G2D_G2D_OAM_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSystem/g2d/g2d_Image.h"
#include "libs/NitroSystem/g2d/types.h"

typedef struct GXOamAttr GXOamAttr;
typedef struct NNSG2dOAMManageArea NNSG2dOAMManageArea;
typedef struct NNSG2dOamManagerInstance NNSG2dOamManagerInstance;
typedef struct NNSG2dPaletteData NNSG2dPaletteData;
typedef struct NNSiG2dOamCache NNSiG2dOamCache;
typedef struct UnkMgr_0212417c_NNS_G2dEntryOamManagerOamWithAffineIdx UnkMgr_0212417c_NNS_G2dEntryOamManagerOamWithAffineIdx;
typedef struct UnkOam_020c1788 UnkOam_020c1788;

typedef enum NNSG2dOamType {
    NNS_G2D_OAMTYPE_MAIN = 0,
    NNS_G2D_OAMTYPE_SUB = 1
} NNSG2dOamType;

typedef struct { u16 attr0, attr1, attr2; s16 pa; u16 unk_8[3]; s16 pb; u16 unk_10[3]; s16 pc; u16 unk_18[3]; s16 pd; } GXOamAffine;

struct NNSG2dOAMManageArea {
    /* 000 */ u16 fromIdx;
    /* 002 */ u16 toIdx;  /* inclusive */
    /* 004 */ u16 currentIdx;  /* next free */
};

struct NNSG2dOamManagerInstance {
    /* 000 */ NNSG2dOamType type;
    /* 004 */ NNSG2dOAMManageArea manageAreaOam;
    /* 00a */ NNSG2dOAMManageArea manageAreaAffine;
    /* 010 */ u16 GUID;  /* from numRegisterdInstance_, written into the owner tables */
    /* 012 */ u16 pad_12;
    /* 014 */ BOOL bFastTransferEnable;  /* 1: whole range by one load; 0: 6 bytes per entry, so that other affine data stays */
    /* 018 */ u32 unk_18;  /* not accessed in this segment */
};

struct NNSG2dPaletteData {
    /* 000 */ GXTexFmt fmt;
    /* 004 */ BOOL bExtendedPlt;
    /* 008 */ u32 szByte;
    /* 00c */ void *pRawData;
};

struct NNSiG2dOamCache {
    /* 000 */ u16 oamOwner[128];  /* GUID or ffff */
    /* 100 */ union { GXOamAttr oamAttr[128]; GXOamAffine oamAffine[32]; };
    /* 500 */ u16 affineOwner[32];  /* GUID or ffff */
};

typedef void (*CopyFunc)(void *src, u32 offset, u32 size);

struct UnkOam_020c1788 {
    union {
        u32 attr01;
        struct {
            u32 pad0 : 8;
            u32 rsMode : 2;
            u32 pad1 : 22;
        };
        struct {
            u16 attr0;
            u16 attr1;
        };
    };
    u16 attr2;
    u16 attr3;
};

struct UnkMgr_0212417c_NNS_G2dEntryOamManagerOamWithAffineIdx {
    u8 pad0[0x100];
    UnkOam_020c1788 oam[128];
    u8 pad500[0x40];
};

#ifdef __cplusplus
extern "C" {
#endif

extern const CopyFunc funcTbl_g2d_OAM[];
extern u16 numRegisterdInstance_;
extern UnkMgr_0212417c_NNS_G2dEntryOamManagerOamWithAffineIdx oamCache_[];
extern u8 data_0212427c[];
extern u8 data_0212467c[];
extern u8 data_021246bc[];
extern u8 data_021247bc[];
extern u8 data_02124bbc[];
extern u8 data_02124bfc[];
extern u8 data_02124cfc[];
extern u8 data_021250fc[];

void CpuLoadOAMSub_(s32 p0, s32 p1, s32 p2);
void CpuLoadOAMMain_(s32 p0, s32 p1, s32 p2);
void NNS_G2dInitOamManagerModule(void);
BOOL NNS_G2dGetNewOamManagerInstanceAsFastTransferMode(NNSG2dOamManagerInstance *o, u16 start, u16 n, s32 screen);
BOOL NNS_G2dEntryOamManagerOamWithAffineIdx(NNSG2dOamManagerInstance *c, const UnkOam_020c1788 *src, u16 affine);
u16 NNS_G2dEntryOamManagerAffine(NNSG2dOamManagerInstance *c, const NNSG2dPaletteData *m);
void NNS_G2dApplyOamManagerToHW(NNSG2dOamManagerInstance *p);
void NNS_G2dResetOamManagerBuffer(NNSG2dOamManagerInstance *h);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_G2D_G2D_OAM_H */
