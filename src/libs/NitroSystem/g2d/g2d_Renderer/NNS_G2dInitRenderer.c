#include <nitro/types.h>
#include <w43/rnd.h>

#pragma thumb on

typedef struct UnkStruct_020c2704 {
    u8 pad0[0x70];
    u32 unk70;
    u32 unk74;
    u32 unk78;
    u32 unk7c;
    u32 unk80;
    u32 unk84;
    u16 unk88;
    u16 unk8a;
    u32 unk8c;
    u32 unk90;
    u16 unk94;
} UnkStruct_020c2704;

extern u8 mtxCacheBuffer_[];
extern u8 mtxStateStack_[];
void MIi_CpuClearFast(u32 val, void *dst, u32 size);
void NNS_G2dInitRndCore(UnkStruct_020c2704 *o);

void NNS_G2dInitRenderer(UnkStruct_020c2704 *o) {
    int i;
    NNS_G2dInitRndCore(o);
    o->unk80 = 0;
    o->unk84 = 0;
    o->unk88 = 0;
    o->unk8a = 0;
    o->unk8c = 0;
    o->unk90 = 0;
    o->unk70 = 0;
    o->unk74 = 0;
    o->unk78 = 0;
    o->unk7c = 0;
    o->unk94 = 0;
    currentMtxCachePos_.idx = 0;
    *(u16 *)&firstSRTransformedMtxIdx_ = 0xfffe;
    for (i = 0; i < 32; i++) {
        MIi_CpuClearFast(-1, mtxCacheBuffer_ + i * 32 + 0x10, 0x10);
    }
    currentMtxCachePos_.stackTop = 0;
    currentMtxCachePos_.count = 0;
    MIi_CpuClearFast(0, mtxStateStack_, 0x100);
    currentMtxCachePos_.flag = 0;
}

#pragma thumb reset
