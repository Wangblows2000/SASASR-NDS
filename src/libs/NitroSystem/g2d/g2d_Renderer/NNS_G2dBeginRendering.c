#include <nitro/types.h>
#include <w43/rnd.h>

#pragma thumb on

extern u8 mtxCacheBuffer_[];
extern u8 mtxStateStack_[];
void MIi_CpuClearFast(u32 val, void *dst, u32 size);
void NNSi_G2dIdentity(void);

void NNS_G2dBeginRendering(W43Renderer *r) {
    int i;
    currentMtxCachePos_.rnd = r;
    currentMtxCachePos_.idx = 0;
    *(u16 *)&firstSRTransformedMtxIdx_ = 0xfffe;
    for (i = 0; i < currentMtxCachePos_.stackTop; i++) {
        MIi_CpuClearFast(-1, mtxCacheBuffer_ + i * 32 + 0x10, 0x10);
    }
    currentMtxCachePos_.stackTop = 0;
    currentMtxCachePos_.count = 0;
    MIi_CpuClearFast(0, mtxStateStack_, 0x100);
    *(vu32 *)0x04000444 = 0;
    *(vu32 *)0x04000454 = 0;
    NNSi_G2dIdentity();
}

#pragma thumb reset
