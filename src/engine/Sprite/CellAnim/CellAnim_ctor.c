#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x10];
    void *f10;
} UnkArg_0203d4a8;

typedef struct {
    UnkArg_0203d4a8 *f0;
    void *f4;
    u8 f8[0x58];
    void *f60;
} UnkStruct_0203d4a8;

void NNS_G2dGetUnpackedAnimBank(void *, void **);
void *NNS_G2dGetAnimSequenceByIdx(void *, int);
void NNS_G2dInitCellAnimation(void *, void *, void *);

UnkStruct_0203d4a8 *CellAnim_ctor(UnkStruct_0203d4a8 *p, void *b, UnkArg_0203d4a8 *c) {
    p->f0 = c;
    p->f4 = NULL;
    NNS_G2dGetUnpackedAnimBank(b, &p->f4);
    NNS_G2dInitCellAnimation(p->f8, NNS_G2dGetAnimSequenceByIdx(p->f4, 0), c->f10);
    p->f60 = b;
    return p;
}

#pragma thumb reset
