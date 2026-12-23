#include <nitro/types.h>
#include "w42/exphead.h"

typedef struct {
    void *start;
    void *end;
} UnkRegion_020c0684;

W42MemBlk *func_020c03ec(W42ExpHead *e, W42MemBlk *blk);
void *func_020c0428(UnkRegion_020c0684 *r, u16 sig);
void func_020c0408(W42ExpHead *e, void *blk, W42MemBlk *prev);

static inline void *GetBody_020c0684(W42MemBlk *b) {
    return (u8 *)b + sizeof(W42MemBlk);
}

static inline void *GetEnd_020c0684(W42MemBlk *b) {
    return (void *)((u32)GetBody_020c0684(b) + b->size);
}

#pragma thumb on
BOOL func_020c0684(W42ExpHead *e, const UnkRegion_020c0684 *r) {
    UnkRegion_020c0684 reg;
    W42MemBlk *prev;
    W42MemBlk *blk;

    reg = *r;
    prev = NULL;
    for (blk = e->freeList.head; blk != NULL; blk = blk->next) {
        if ((void *)blk < r->start) {
            prev = blk;
            continue;
        }
        if ((void *)blk == r->end) {
            reg.end = GetEnd_020c0684(blk);
            func_020c03ec(e, blk);
        }
        break;
    }
    if (prev != NULL && GetEnd_020c0684(prev) == r->start) {
        reg.start = prev;
        prev = func_020c03ec(e, prev);
    }
    if ((u32)reg.end - (u32)reg.start < 0x10)
        return FALSE;
    func_020c0408(e, func_020c0428(&reg, 0x4652), prev);
    return TRUE;
}
#pragma thumb reset
