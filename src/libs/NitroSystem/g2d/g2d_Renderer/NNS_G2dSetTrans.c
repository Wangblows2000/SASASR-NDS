#include <nitro/types.h>
#include <w43/rnd.h>

#pragma thumb on

extern W43Mtx22 mtxStackFor2DHW_[];
extern u32 fxZStack_[];

void NNS_G2dSetTrans(s32 tx, s32 ty, u32 z) {
    u32 idx = currentMtxCachePos_.idx;
    mtxStack_[idx].tx = tx;
    mtxStack_[idx].ty = ty;
    if (!currentMtxCachePos_.flag) {
        mtxStackFor2DHW_[idx].tx = tx;
        mtxStackFor2DHW_[idx].ty = ty;
    }
    fxZStack_[idx] = z;
}

#pragma thumb reset
