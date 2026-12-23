#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 v;
} UnkKey_0203e338;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    UnkKey_0203e338 f14;
} UnkStruct_0203e338;

void NNS_G2dGetUnpackedCellBank(void *, s32 *);

UnkStruct_0203e338 *CellInfo_ctor(UnkStruct_0203e338 *p, void *b, UnkKey_0203e338 k) {
    p->f0 = 0;
    p->f4 = 0;
    p->f8 = 0;
    p->fc = 0;
    p->f10 = 0;
    p->f14 = k;
    NNS_G2dGetUnpackedCellBank(b, &p->f10);
    return p;
}

#pragma thumb reset
