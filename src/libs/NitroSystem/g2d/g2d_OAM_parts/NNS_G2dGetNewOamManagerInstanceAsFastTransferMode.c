#include <nitro/types.h>
#include "base.h"

typedef struct GXOamAttr GXOamAttr;
typedef struct NNSG2dOAMManageArea NNSG2dOAMManageArea;
typedef struct NNSG2dOamManagerInstance NNSG2dOamManagerInstance;
typedef struct NNSiG2dOamCache NNSiG2dOamCache;

typedef enum NNSG2dOamType {
    NNS_G2D_OAMTYPE_MAIN = 0,
    NNS_G2D_OAMTYPE_SUB = 1
} NNSG2dOamType;

typedef struct { u16 attr0, attr1, attr2; s16 pa; u16 unk_8[3]; s16 pb; u16 unk_10[3]; s16 pc; u16 unk_18[3]; s16 pd; } GXOamAffine;

struct GXOamAttr {
    /* 000 */ u32 attr01;
    /* 004 */ u16 attr2;
    /* 006 */ u16 attr3;
};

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

struct NNSiG2dOamCache {
    /* 000 */ u16 oamOwner[128];  /* GUID or ffff */
    /* 100 */ union { GXOamAttr oamAttr[128]; GXOamAffine oamAffine[32]; };
    /* 500 */ u16 affineOwner[32];  /* GUID or ffff */
};

#pragma thumb on

/* OAM manager: owner id of every OAM entry / affine entry, one table per screen. */

extern NNSiG2dOamCache oamCache_[];
extern u16 numRegisterdInstance_;
void MIi_CpuClear16(u16 val, void *dst, u32 size);

static inline BOOL IsFree(u16 *tab, u16 s, u16 e) {
    u16 *p;
    u16 *q;
    p = (u16 *)((u8 *)tab + s * 2);
    q = (u16 *)((u8 *)tab + e * 2);
    for (; p <= q;) {
        if (*p != 0xffff) {
            return FALSE;
        }
        p++;
    }
    return TRUE;
}

/* The cast differs from IsFree's on purpose: only the scaled index is shared. */
static inline void Occupy(u16 *tab, u16 s, u16 e, u16 id) {
    MIi_CpuClear16(id, (u16 *)((u32)tab + s * 2), (e - s + 1) * 2);
}

static inline void SetRegion(NNSG2dOAMManageArea *r, u16 from, u16 to) {
    r->fromIdx = from;
    r->toIdx = to;
    r->currentIdx = from;
}

static inline u16 NewId(void) {
    return numRegisterdInstance_++;
}

BOOL NNS_G2dGetNewOamManagerInstanceAsFastTransferMode(NNSG2dOamManagerInstance *o, u16 start, u16 n, s32 screen) {
    NNSiG2dOamCache *t = &oamCache_[screen];
    u16 end = start + (n - 1);
    if (IsFree(t->oamOwner, start, end)) {
        o->GUID = NewId();
        SetRegion(&o->manageAreaOam, start, end);
        Occupy(t->oamOwner, start, end, o->GUID);
    } else {
        return FALSE;
    }
    {
        u16 s2 = start >> 2;
        u16 e2 = s2 + ((u16)(n >> 2) - 1);
        u16 *tb = oamCache_[screen].affineOwner;
        if (IsFree(tb, s2, e2)) {
            SetRegion(&o->manageAreaAffine, s2, e2);
            Occupy(tb, s2, e2, o->GUID);
        } else {
            return FALSE;
        }
    }
    o->bFastTransferEnable = TRUE;
    o->type = screen;
    return TRUE;
}

#pragma thumb reset
