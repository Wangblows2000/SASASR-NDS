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

typedef struct UnkCb_020c2074 {
    u8 pad0[0x34];
    BOOL (*begin)(u32 p, UnkMtx_021252cc *m, struct UnkCb_020c2074 *cb);
    void (*end)(void *r, struct UnkCb_020c2074 *cb, u32 p, UnkMtx_021252cc *m);
} UnkCb_020c2074;

typedef struct UnkRenderer_020c2074 {
    u8 pad0[0x74];
    UnkCb_020c2074 *cb;
} UnkRenderer_020c2074;

typedef struct UnkStruct_0212513c {
    u32 unk0;
    u32 flag;
    UnkRenderer_020c2074 *rnd;
    u32 idx;
} UnkStruct_0212513c;

typedef struct UnkStruct_02113a38 {
    u8 pad0[0x18];
    s32 tx;
    s32 ty;
} UnkStruct_02113a38;

typedef struct UnkStruct_020c2074 {
    u8 pad0[0x30];
    BOOL drawn;
} UnkStruct_020c2074;

extern UnkStruct_0212513c currentMtxCachePos_;
extern UnkMtx_021252cc mtxStack_[];
extern UnkStruct_02113a38 firstSRTransformedMtxIdx_;
extern UnkMtx_021252cc mtxI_;

static inline UnkMtx_021252cc *GetCurMtx(void) {
    if (currentMtxCachePos_.flag) {
        firstSRTransformedMtxIdx_.tx = mtxStack_[currentMtxCachePos_.idx].tx;
        firstSRTransformedMtxIdx_.ty = mtxStack_[currentMtxCachePos_.idx].ty;
        return &mtxI_;
    }
    return &mtxStack_[currentMtxCachePos_.idx];
}

void RndCoreCBFuncBeforeCell_(UnkStruct_020c2074 *o, u32 p) {
    UnkCb_020c2074 *cb = currentMtxCachePos_.rnd->cb;
    if (cb->begin != 0) {
        if (!cb->begin(p, GetCurMtx(), cb)) {
            o->drawn = FALSE;
            return;
        }
        o->drawn = TRUE;
    }
    if (cb->end != 0) {
        cb->end(currentMtxCachePos_.rnd, cb, p, GetCurMtx());
    }
}

#pragma thumb reset
