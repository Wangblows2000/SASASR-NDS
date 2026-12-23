#include <nitro/types.h>
#include "base.h"

typedef struct MtxFx32 MtxFx32;
typedef struct UnkStruct_0212513c_NNSi_G2dIdentity UnkStruct_0212513c_NNSi_G2dIdentity;

typedef s32 fx32;

struct MtxFx32 {
    /* 000 */ fx32 _00;
    /* 004 */ fx32 _01;
    /* 008 */ fx32 _10;
    /* 00c */ fx32 _11;
    /* 010 */ fx32 _20;
    /* 014 */ fx32 _21;
};

struct UnkStruct_0212513c_NNSi_G2dIdentity {
    u32 unk0;
    u32 flag;
    u32 unk8;
    u32 idx;
};

#pragma thumb on

extern UnkStruct_0212513c_NNSi_G2dIdentity currentMtxCachePos_;
extern u32 fxZStack_[];
extern MtxFx32 mtxStack_[];
extern MtxFx32 mtxStackFor2DHW_[];

void NNSi_G2dIdentity(void) {
    if (currentMtxCachePos_.flag) {
        mtxStack_[currentMtxCachePos_.idx]._20 = 0;
        mtxStack_[currentMtxCachePos_.idx]._21 = 0;
    } else {
        MtxFx32 *m = &mtxStack_[currentMtxCachePos_.idx];
        m->_00 = 0x1000;
        m->_01 = 0;
        m->_10 = 0;
        m->_11 = 0x1000;
        m->_20 = 0;
        m->_21 = 0;
        mtxStackFor2DHW_[currentMtxCachePos_.idx] = *m;
    }
    fxZStack_[currentMtxCachePos_.idx] = 0;
}

#pragma thumb reset
