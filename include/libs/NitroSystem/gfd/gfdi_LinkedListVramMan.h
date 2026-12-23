#ifndef LIBS_NITROSYSTEM_GFD_GFDI_LINKEDLISTVRAMMAN_H
#define LIBS_NITROSYSTEM_GFD_GFDI_LINKEDLISTVRAMMAN_H

#include <nitro/types.h>
#include "base.h"

typedef struct NNSiGfdLnkVramBlock NNSiGfdLnkVramBlock;
typedef struct W42VBlk W42VBlk;
typedef struct W42VRegion W42VRegion;

struct NNSiGfdLnkVramBlock {
    /* 000 */ u32 addr;
    /* 004 */ u32 szByte;
    /* 008 */ struct NNSiGfdLnkVramBlock *pBlkPrev;
    /* 00c */ struct NNSiGfdLnkVramBlock *pBlkNext;
};

struct W42VBlk {
    u32 start;
    u32 size;
    struct W42VBlk *prev;
    struct W42VBlk *next;
};

struct W42VRegion {
    u32 start;
    u32 end;
};

#ifdef __cplusplus
extern "C" {
#endif

BOOL TryToMergeBlockRegion_(W42VBlk **list, W42VBlk **free, W42VRegion *r);
void NNSi_GfdDumpLnkVramManFreeListInfo(NNSiGfdLnkVramBlock *n, void (*cb)(u32, u32, void *), void *arg);
void NNSi_GfdInitLnkVramMan(u8 *p0);
W42VBlk *NNSi_GfdInitLnkVramBlockPool(W42VBlk *b, u32 n);
s32 NNSi_GfdAddNewFreeBlock(u8 *p0, u8 *p1, s32 p2, s32 p3);
BOOL NNSi_GfdAllocLnkVram(s32 p0, s32 p1, s32 p2, s32 p3);
BOOL NNSi_GfdAllocLnkVramAligned(W42VBlk **list, W42VBlk **free, u32 *out, u32 size, u32 align);
void NNSi_GfdMergeAllFreeBlocks(W42VBlk **list, W42VBlk **free);
BOOL NNSi_GfdFreeLnkVram(W42VBlk **list, W42VBlk **free, u32 start, u32 size);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_GFD_GFDI_LINKEDLISTVRAMMAN_H */
