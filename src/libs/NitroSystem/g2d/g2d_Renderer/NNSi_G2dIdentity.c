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
    u32 unk0;
    u32 flag;
    u32 unk8;
    u32 idx;
} UnkStruct_0212513c;

extern UnkStruct_0212513c currentMtxCachePos_;
extern u32 fxZStack_[];
extern UnkMtx_021252cc mtxStack_[];
extern UnkMtx_021252cc mtxStackFor2DHW_[];

void NNSi_G2dIdentity(void) {
    if (currentMtxCachePos_.flag) {
        mtxStack_[currentMtxCachePos_.idx].tx = 0;
        mtxStack_[currentMtxCachePos_.idx].ty = 0;
    } else {
        UnkMtx_021252cc *m = &mtxStack_[currentMtxCachePos_.idx];
        m->a = 0x1000;
        m->b = 0;
        m->c = 0;
        m->d = 0x1000;
        m->tx = 0;
        m->ty = 0;
        mtxStackFor2DHW_[currentMtxCachePos_.idx] = *m;
    }
    fxZStack_[currentMtxCachePos_.idx] = 0;
}

#pragma thumb reset
