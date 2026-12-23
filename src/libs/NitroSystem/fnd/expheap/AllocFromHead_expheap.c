#include <nitro/types.h>
#include "w42/exphead.h"

static inline u16 GetMode_020c058c(W42ExpHead *e) {
    return e->attr.word & 1;
}

#pragma thumb on
void *AllocFromHead_expheap(W42ExpHead *heap, u32 size, s32 align) {
    s32 firstFit;
    W42MemBlk *found;
    void *bestAddr;
    W42MemBlk *blk;
    u32 best;
    W42ExpHead *e;
    e = (W42ExpHead *)((u8 *)heap + 0x24);
    firstFit = (GetMode_020c058c(e) == 0);
    found = NULL;
    best = 0xffffffff;
    bestAddr = NULL;
    for (blk = e->freeList.head; blk != NULL; blk = blk->next) {
        u8 *body = (u8 *)(blk + 1);
        u8 *addr = (u8 *)(((align - 1) + (u32)body) & ~(align - 1));
        u32 need = size + (addr - body);
        if (blk->size >= need && best > blk->size) {
            best = blk->size;
            found = blk;
            bestAddr = addr;
            if (firstFit != 0 || best == size)
                break;
        }
    }
    if (found != NULL)
        return ((void *(*)(W42ExpHead *, W42MemBlk *, void *, u32, s32))AllocUsedBlockFromFreeBlock)(e, found, bestAddr, size, 0);
    return NULL;
}
#pragma thumb reset
