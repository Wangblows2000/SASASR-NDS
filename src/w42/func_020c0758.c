#include <nitro/types.h>
#include "w42/exphead.h"

typedef struct {
    void *start;
    void *end;
} UnkRegion_020c0758;

void func_020c03d0(UnkRegion_020c0758 *r, W42MemBlk *blk);
W42MemBlk *func_020c03ec(W42BlkList *l, W42MemBlk *blk);
BOOL func_020c0684(W42ExpHead *e, UnkRegion_020c0758 *r);

#pragma thumb on
void func_020c0758(void *heap, void *mem) {
    W42ExpHead *e = (W42ExpHead *)((u8 *)heap + 0x24);
    W42MemBlk *blk = (W42MemBlk *)((u8 *)mem - 0x10);
    UnkRegion_020c0758 r;
    func_020c03d0(&r, blk);
    func_020c03ec(&e->usedList, blk);
    func_020c0684(e, &r);
}
#pragma thumb reset
