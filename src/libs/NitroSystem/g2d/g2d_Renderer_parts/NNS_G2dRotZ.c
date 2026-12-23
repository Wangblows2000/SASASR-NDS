#include <nitro/types.h>
#include "base.h"

typedef struct MtxFx32 MtxFx32;
typedef struct MtxStateEntry MtxStateEntry;
typedef struct W43Renderer_NNS_G2dRotZ W43Renderer_NNS_G2dRotZ;
typedef struct W43RndCb_NNS_G2dRotZ W43RndCb_NNS_G2dRotZ;
typedef struct W43RndState_NNS_G2dRotZ W43RndState_NNS_G2dRotZ;
typedef struct W43TmpMtx W43TmpMtx;

typedef s32 fx32;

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

struct W43TmpMtx {
    u8 pad0[0x18];
    s32 tx;
    s32 ty;
};

struct W43RndCb_NNS_G2dRotZ {
    u8 pad0[0x34];
    BOOL (*begin)(u32 p, MtxFx32 *m, struct W43RndCb_NNS_G2dRotZ *cb);
    void (*end)(void *r, struct W43RndCb_NNS_G2dRotZ *cb, u32 p, MtxFx32 *m);
    void (*draw)(void *r, struct W43RndCb_NNS_G2dRotZ *cb, u32 p, MtxFx32 *m);
};

struct W43Renderer_NNS_G2dRotZ {
    u8 pad0[0x74];
    W43RndCb_NNS_G2dRotZ *cb;
};

struct W43RndState_NNS_G2dRotZ {
    u16 stackTop;
    u16 count;
    u32 flag;
    W43Renderer_NNS_G2dRotZ *rnd;
    u32 idx;
};

extern W43RndState_NNS_G2dRotZ currentMtxCachePos_;
extern MtxFx32 mtxStack_[];
extern W43TmpMtx firstSRTransformedMtxIdx_;

#pragma thumb on

extern MtxFx32 mtxStackFor2DHW_[];
extern MtxStateEntry mtxStateStack_[];
void NNSi_G2dMtxConcat32(const MtxFx32 *a, const MtxFx32 *b, MtxFx32 *out);

static inline BOOL IsMarked(void) {
    return (BOOL)((!currentMtxCachePos_.flag && *(u16 *)&firstSRTransformedMtxIdx_ != 0xfffe) ? TRUE : FALSE);
}

void NNS_G2dRotZ(s32 sinv, s32 cosv) {
    MtxFx32 m;
    MtxStateEntry *e;
    u32 i;

    m._01 = sinv;
    m._10 = -sinv;
    m._20 = 0;
    m._21 = 0;
    /* index read before the diagonal stores; volatile keeps it there */
    i = *(volatile u32 *)&currentMtxCachePos_.idx;
    m._00 = cosv;
    m._11 = cosv;
    NNSi_G2dMtxConcat32(&m, &mtxStack_[i], &mtxStack_[i]);
    NNSi_G2dMtxConcat32(&m, &mtxStackFor2DHW_[currentMtxCachePos_.idx], &mtxStackFor2DHW_[currentMtxCachePos_.idx]);
    if (!IsMarked()) {
        *(u16 *)&firstSRTransformedMtxIdx_ = currentMtxCachePos_.idx;
    }
    e = &mtxStateStack_[(u16)currentMtxCachePos_.idx];
    switch (e->state) {
    case 0:
    case 2:
    case 3:
        e->groupID = currentMtxCachePos_.count++;
        e->state = 1;
        break;
    case 1:
        break;
    }
}

#pragma thumb reset
