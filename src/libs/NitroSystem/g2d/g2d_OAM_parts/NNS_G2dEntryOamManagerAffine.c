// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "base.h"

typedef struct NNSG2dOAMManageArea NNSG2dOAMManageArea;
typedef struct NNSG2dOamManagerInstance NNSG2dOamManagerInstance;
typedef struct NNSG2dPaletteData NNSG2dPaletteData;
typedef struct UnkAff_020c181c UnkAff_020c181c;
typedef struct UnkMgr_0212417c_NNS_G2dEntryOamManagerAffine UnkMgr_0212417c_NNS_G2dEntryOamManagerAffine;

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

typedef enum NNSG2dOamType {
    NNS_G2D_OAMTYPE_MAIN = 0,
    NNS_G2D_OAMTYPE_SUB = 1
} NNSG2dOamType;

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

struct UnkAff_020c181c {
    u16 pad0[3];
    s16 pa;
    u16 pad8[3];
    s16 pb;
    u16 pad10[3];
    s16 pc;
    u16 pad18[3];
    s16 pd;
};

struct UnkMgr_0212417c_NNS_G2dEntryOamManagerAffine {
    u8 pad0[0x100];
    UnkAff_020c181c aff[32];
    u8 pad500[0x40];
};

#pragma thumb on
#pragma opt_propagation off

extern "C" UnkMgr_0212417c_NNS_G2dEntryOamManagerAffine oamCache_[];

static inline UnkAff_020c181c *GetAffBuf(u32 idx) {
    return oamCache_[idx].aff;
}

static inline BOOL IsValid(const NNSG2dOamManagerInstance *c) {
    return c->manageAreaAffine.currentIdx <= c->manageAreaAffine.toIdx + 1 && c->manageAreaAffine.fromIdx <= c->manageAreaAffine.toIdx;
}

static inline u16 GetCapacity(const NNSG2dOamManagerInstance *c) {
    if (IsValid(c)) {
        return c->manageAreaAffine.toIdx - c->manageAreaAffine.currentIdx + 1;
    }
    return 0;
}

static inline BOOL HasSpace(const NNSG2dOamManagerInstance *c, u16 n) {
    if (GetCapacity(c) >= n) {
        return TRUE;
    } else {
        return FALSE;
    }
}

extern "C" u16 NNS_G2dEntryOamManagerAffine(NNSG2dOamManagerInstance *c, const NNSG2dPaletteData *m) {
    if (HasSpace(c, 1)) {
        u16 i = c->manageAreaAffine.currentIdx;
        UnkAff_020c181c *dst = &GetAffBuf((u32)c->type)[i];
        dst->pa = m->fmt >> 4;
        dst->pb = m->bExtendedPlt >> 4;
        dst->pc = (s32)m->szByte >> 4;
        dst->pd = (s32)m->pRawData >> 4;
        c->manageAreaAffine.currentIdx = i + 1;
        return i;
    }
    return 0xfffe;
}

#pragma thumb reset
