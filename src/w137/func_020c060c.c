#include <nitro/types.h>
#include "w42/exphead.h"

static inline u16 GetMode_020c060c(W42ExpHead *e) {
    return e->attr.word & 1;
}

#pragma thumb on
void *func_020c060c(W42ExpHead *e, u32 size, s32 align) {
    s32 firstFit;
    W42MemBlk *found;
    void *bestAddr;
    W42MemBlk *blk;
    u32 best;
    e = (W42ExpHead *)((u8 *)e + 0x24);
    firstFit = (GetMode_020c060c(e) == 0);
    found = NULL;
    best = 0xffffffff;
    bestAddr = NULL;
    for (blk = e->freeList.tail; blk != NULL; blk = blk->prev) {
        u8 *body = (u8 *)(blk + 1);
        u8 *addr = (u8 *)((blk->size + (u32)body - size) & ~(align - 1));
        if ((s32)(addr - body) >= 0 && best > blk->size) {
            best = blk->size;
            found = blk;
            bestAddr = addr;
            if (firstFit != 0 || best == size)
                break;
        }
    }
    if (found != NULL)
        return ((void *(*)(W42ExpHead *, W42MemBlk *, void *, u32, s32))func_020c0490)(e, found, bestAddr, size, 1);
    return NULL;
}
#pragma thumb reset
