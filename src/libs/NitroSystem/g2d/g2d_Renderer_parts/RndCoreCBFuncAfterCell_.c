#include <nitro/types.h>
#include "base.h"

typedef struct MtxFx32 MtxFx32;
typedef struct W43Renderer_RndCoreCBFuncAfterCell_ W43Renderer_RndCoreCBFuncAfterCell_;
typedef struct W43RndCb_RndCoreCBFuncAfterCell_ W43RndCb_RndCoreCBFuncAfterCell_;
typedef struct W43RndState_RndCoreCBFuncAfterCell_ W43RndState_RndCoreCBFuncAfterCell_;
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

struct W43TmpMtx {
    u8 pad0[0x18];
    s32 tx;
    s32 ty;
};

struct W43RndCb_RndCoreCBFuncAfterCell_ {
    u8 pad0[0x34];
    BOOL (*begin)(u32 p, MtxFx32 *m, struct W43RndCb_RndCoreCBFuncAfterCell_ *cb);
    void (*end)(void *r, struct W43RndCb_RndCoreCBFuncAfterCell_ *cb, u32 p, MtxFx32 *m);
    void (*draw)(void *r, struct W43RndCb_RndCoreCBFuncAfterCell_ *cb, u32 p, MtxFx32 *m);
};

struct W43Renderer_RndCoreCBFuncAfterCell_ {
    u8 pad0[0x74];
    W43RndCb_RndCoreCBFuncAfterCell_ *cb;
};

struct W43RndState_RndCoreCBFuncAfterCell_ {
    u16 stackTop;
    u16 count;
    u32 flag;
    W43Renderer_RndCoreCBFuncAfterCell_ *rnd;
    u32 idx;
};

extern W43RndState_RndCoreCBFuncAfterCell_ currentMtxCachePos_;
extern MtxFx32 mtxStack_[];
extern W43TmpMtx firstSRTransformedMtxIdx_;
extern MtxFx32 mtxI_;

#pragma thumb on

static inline MtxFx32 *GetCurMtx(void) {
    if (currentMtxCachePos_.flag) {
        firstSRTransformedMtxIdx_.tx = mtxStack_[currentMtxCachePos_.idx]._20;
        firstSRTransformedMtxIdx_.ty = mtxStack_[currentMtxCachePos_.idx]._21;
        return &mtxI_;
    }
    return &mtxStack_[currentMtxCachePos_.idx];
}

void RndCoreCBFuncAfterCell_(void *o, u32 p) {
    W43RndCb_RndCoreCBFuncAfterCell_ *cb = currentMtxCachePos_.rnd->cb;
    if (cb->draw != 0) {
        cb->draw(currentMtxCachePos_.rnd, cb, p, GetCurMtx());
    }
}

#pragma thumb reset
