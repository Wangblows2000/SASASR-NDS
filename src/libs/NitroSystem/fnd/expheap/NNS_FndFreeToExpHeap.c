#include <nitro/types.h>
#include "w42/exphead.h"

typedef struct {
    void *start;
    void *end;
} UnkRegion_020c0758;

void GetRegionOfMBlock(UnkRegion_020c0758 *r, W42MemBlk *blk);
W42MemBlk *RemoveMBlock(W42BlkList *l, W42MemBlk *blk);
BOOL RecycleRegion(W42ExpHead *e, UnkRegion_020c0758 *r);

#pragma thumb on
void NNS_FndFreeToExpHeap(void *heap, void *mem) {
    W42ExpHead *e = (W42ExpHead *)((u8 *)heap + 0x24);
    W42MemBlk *blk = (W42MemBlk *)((u8 *)mem - 0x10);
    UnkRegion_020c0758 r;
    GetRegionOfMBlock(&r, blk);
    RemoveMBlock(&e->usedList, blk);
    RecycleRegion(e, &r);
}
#pragma thumb reset
