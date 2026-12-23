#include <nitro/types.h>
#include "base.h"

typedef union MtxFx22 MtxFx22;
typedef struct MtxFx32 MtxFx32;
typedef struct MtxStateEntry MtxStateEntry;
typedef struct NNSG2dRndCore2DMtxCache NNSG2dRndCore2DMtxCache;
typedef struct UnkStruct_02113a38_NNSi_G2dMCMStoreCurrentMtxToMtxCache UnkStruct_02113a38_NNSi_G2dMCMStoreCurrentMtxToMtxCache;
typedef struct UnkStruct_0212513c_NNSi_G2dMCMStoreCurrentMtxToMtxCache UnkStruct_0212513c_NNSi_G2dMCMStoreCurrentMtxToMtxCache;

typedef s32 fx32;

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

struct NNSG2dRndCore2DMtxCache {
    /* 000 */ MtxFx22 m22;  /* inverse scale and rotation for the 2D hardware */
    /* 010 */ u16 affineIndex[4][2];  /* [flipV << 1 | flipH][surface type - 1] */
};

struct UnkStruct_0212513c_NNSi_G2dMCMStoreCurrentMtxToMtxCache {
    u16 count;
    u16 pad2;
    u32 flag;
    u32 unk8;
    u32 idx;
};

struct UnkStruct_02113a38_NNSi_G2dMCMStoreCurrentMtxToMtxCache {
    u8 pad0[0x18];
    s32 tx;
    s32 ty;
};

#pragma thumb on

extern UnkStruct_0212513c_NNSi_G2dMCMStoreCurrentMtxToMtxCache currentMtxCachePos_;
extern MtxStateEntry mtxStateStack_[];
extern NNSG2dRndCore2DMtxCache mtxCacheBuffer_[];
extern MtxFx32 mtxStack_[];
extern MtxFx32 mtxStackFor2DHW_[];
extern UnkStruct_02113a38_NNSi_G2dMCMStoreCurrentMtxToMtxCache firstSRTransformedMtxIdx_;
extern MtxFx32 mtxI_;
void MIi_CpuClearFast(u32 val, void *dst, u32 size);

static inline MtxFx32 *GetCurMtx(void) {
    if (currentMtxCachePos_.flag) {
        firstSRTransformedMtxIdx_.tx = mtxStack_[currentMtxCachePos_.idx]._20;
        firstSRTransformedMtxIdx_.ty = mtxStack_[currentMtxCachePos_.idx]._21;
        return &mtxI_;
    }
    return &mtxStackFor2DHW_[currentMtxCachePos_.idx];
}

static inline BOOL IsPending(MtxStateEntry *e) {
    return e->state == 1 || e->state == 2;
}

void NNSi_G2dMCMStoreCurrentMtxToMtxCache(void) {
    MtxStateEntry *e = &mtxStateStack_[(u16)currentMtxCachePos_.idx];
    if (IsPending(e)) {
        u16 n = currentMtxCachePos_.count;
        u16 key;
        MtxFx32 *m;
        NNSG2dRndCore2DMtxCache *d;
        s32 i;
        if (n < 0x1f) {
            currentMtxCachePos_.count = n + 1;
        }
        key = e->groupID;
        e->mtxCacheIdx = n;
        MIi_CpuClearFast(0xffffffff, ((s32 *)&mtxCacheBuffer_[n].affineIndex), 0x10);
        m = GetCurMtx();
        d = &mtxCacheBuffer_[mtxStateStack_[(u16)currentMtxCachePos_.idx].mtxCacheIdx];
        d->m22.a[0] = m->_00;
        d->m22.a[1] = m->_01;
        d->m22.a[2] = m->_10;
        d->m22.a[3] = m->_11;
        for (i = (u16)currentMtxCachePos_.idx; i >= 0; i--) {
            if (key != mtxStateStack_[i].groupID) break;
            mtxStateStack_[i].state = 3;
            mtxStateStack_[i].mtxCacheIdx = n;
        }
    }
}

#pragma thumb reset
