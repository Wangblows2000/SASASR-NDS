#include <nitro/types.h>

#pragma thumb on

typedef struct UnkMtx_021252cc {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 tx;
    s32 ty;
} UnkMtx_021252cc;

typedef struct UnkStruct_0212513c {
    u16 count;
    u16 pad2;
    u32 flag;
    u32 unk8;
    u32 idx;
} UnkStruct_0212513c;

typedef struct UnkStruct_02113a38 {
    u8 pad0[0x18];
    s32 tx;
    s32 ty;
} UnkStruct_02113a38;

typedef struct UnkStruct_021251cc {
    u16 slot;
    u16 key;
    u16 state;
    u16 pad6;
} UnkStruct_021251cc;

typedef struct UnkStruct_021258cc {
    s32 m[4];
    s32 unk10[4];
} UnkStruct_021258cc;

extern UnkStruct_0212513c currentMtxCachePos_;
extern UnkStruct_021251cc mtxStateStack_[];
extern UnkStruct_021258cc mtxCacheBuffer_[];
extern UnkMtx_021252cc mtxStack_[];
extern UnkMtx_021252cc mtxStackFor2DHW_[];
extern UnkStruct_02113a38 firstSRTransformedMtxIdx_;
extern UnkMtx_021252cc mtxI_;
void MIi_CpuClearFast(u32 val, void *dst, u32 size);

static inline UnkMtx_021252cc *GetCurMtx(void) {
    if (currentMtxCachePos_.flag) {
        firstSRTransformedMtxIdx_.tx = mtxStack_[currentMtxCachePos_.idx].tx;
        firstSRTransformedMtxIdx_.ty = mtxStack_[currentMtxCachePos_.idx].ty;
        return &mtxI_;
    }
    return &mtxStackFor2DHW_[currentMtxCachePos_.idx];
}

static inline BOOL IsPending(UnkStruct_021251cc *e) {
    return e->state == 1 || e->state == 2;
}

void NNSi_G2dMCMStoreCurrentMtxToMtxCache(void) {
    UnkStruct_021251cc *e = &mtxStateStack_[(u16)currentMtxCachePos_.idx];
    if (IsPending(e)) {
        u16 n = currentMtxCachePos_.count;
        u16 key;
        UnkMtx_021252cc *m;
        UnkStruct_021258cc *d;
        s32 i;
        if (n < 0x1f) {
            currentMtxCachePos_.count = n + 1;
        }
        key = e->key;
        e->slot = n;
        MIi_CpuClearFast(0xffffffff, mtxCacheBuffer_[n].unk10, 0x10);
        m = GetCurMtx();
        d = &mtxCacheBuffer_[mtxStateStack_[(u16)currentMtxCachePos_.idx].slot];
        d->m[0] = m->a;
        d->m[1] = m->b;
        d->m[2] = m->c;
        d->m[3] = m->d;
        for (i = (u16)currentMtxCachePos_.idx; i >= 0; i--) {
            if (key != mtxStateStack_[i].key) break;
            mtxStateStack_[i].state = 3;
            mtxStateStack_[i].slot = n;
        }
    }
}

#pragma thumb reset
