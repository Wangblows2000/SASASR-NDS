#include <nitro/types.h>
#include <w43/rnd.h>

#pragma thumb on

extern W43Mtx22 mtxStackFor2DHW_[];
extern u32 fxZStack_[];
void NNSi_G2dMtxConcat32(const W43Mtx22 *a, const W43Mtx22 *b, W43Mtx22 *out);

void NNS_G2dTranslate(s32 x, s32 y, u32 z) {
    if (currentMtxCachePos_.flag) {
        u32 idx = currentMtxCachePos_.idx;
        mtxStack_[idx].tx += x;
        mtxStack_[idx].ty += y;
        fxZStack_[idx] += z;
    } else {
        W43Mtx22 m;
        m.a = 0x1000;
        m.b = 0;
        m.c = 0;
        m.d = 0x1000;
        m.ty = y;
        m.tx = x;
        NNSi_G2dMtxConcat32(&m, &mtxStack_[currentMtxCachePos_.idx], &mtxStack_[currentMtxCachePos_.idx]);
        NNSi_G2dMtxConcat32(&m, &mtxStackFor2DHW_[currentMtxCachePos_.idx], &mtxStackFor2DHW_[currentMtxCachePos_.idx]);
        fxZStack_[currentMtxCachePos_.idx] += z;
    }
}

#pragma thumb reset
