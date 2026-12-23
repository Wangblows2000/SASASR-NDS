#ifndef LIBS_NITROSYSTEM_G2D_G2D_CELLANIMATION_H
#define LIBS_NITROSYSTEM_G2D_G2D_CELLANIMATION_H

#include <nitro/types.h>
#include "base.h"

typedef struct NNSG2dCellDataBank NNSG2dCellDataBank;
typedef struct NNSG2dCellVramTransferData NNSG2dCellVramTransferData;
typedef struct UnkHdr_020c1e20 UnkHdr_020c1e20;
typedef struct UnkSeq_020c1e20 UnkSeq_020c1e20;
typedef struct UnkStruct_020c1e20 UnkStruct_020c1e20;

struct NNSG2dCellVramTransferData {
    /* 000 */ u32 srcDataOffset;
    /* 004 */ u32 szByte;
};

struct UnkSeq_020c1e20 {
    u32 unk0;
    u32 type;
};

struct UnkHdr_020c1e20 {
    u32 unk0;
    u16 num;
};

struct UnkStruct_020c1e20 {
    u32 unk0;
    UnkHdr_020c1e20 *hdr;
    u8 pad8[0x14];
    UnkSeq_020c1e20 *seq;
    u8 pad20[0x10];
    void *cell;
    NNSG2dCellDataBank *bank;
    s32 handle;
    u8 trans[4];
};

#ifdef __cplusplus
extern "C" {
#endif

void ApplyCurrentAnimResult_(UnkStruct_020c1e20 *o);
void NNS_G2dInitCellAnimation(u8 *p0, s32 p1, s32 p2);
void NNS_G2dSetCellAnimationSequence(s32 p0, s32 p1);
void NNS_G2dTickCellAnimation(s32 p0, s32 p1);
void NNS_G2dSetCellAnimationCurrentFrame(s32 p0, s32 p1);
void NNS_G2dRestartCellAnimation(u8 *p0);
void NNS_G2dSetCellAnimationSpeed(u8 *p0, s32 p1);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_G2D_G2D_CELLANIMATION_H */
