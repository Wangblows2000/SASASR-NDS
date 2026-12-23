#include <nitro/types.h>
#include <w43/rnd.h>

#pragma thumb on

static inline W43Mtx22 *GetCurMtx(void) {
    if (currentMtxCachePos_.flag) {
        firstSRTransformedMtxIdx_.tx = mtxStack_[currentMtxCachePos_.idx].tx;
        firstSRTransformedMtxIdx_.ty = mtxStack_[currentMtxCachePos_.idx].ty;
        return &mtxI_;
    }
    return &mtxStack_[currentMtxCachePos_.idx];
}

void RndCoreCBFuncAfterCell_(void *o, u32 p) {
    W43RndCb *cb = currentMtxCachePos_.rnd->cb;
    if (cb->draw != 0) {
        cb->draw(currentMtxCachePos_.rnd, cb, p, GetCurMtx());
    }
}

#pragma thumb reset
