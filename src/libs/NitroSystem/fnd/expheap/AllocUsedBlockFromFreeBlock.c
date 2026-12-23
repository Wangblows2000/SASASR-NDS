#include <nitro/types.h>
/* header prototype takes s32 dir; the target reads dir as a u16 stack arg */
#define AllocUsedBlockFromFreeBlock func_020c0490_hdr_proto
#include "w42/exphead.h"
#undef AllocUsedBlockFromFreeBlock

#pragma thumb on

typedef struct {
    void *start;
    void *end;
} UnkRegion_020c0490;

void GetRegionOfMBlock(UnkRegion_020c0490 *r, W42MemBlk *blk);
W42MemBlk *RemoveMBlock(W42BlkList *l, W42MemBlk *blk);
W42MemBlk *InsertMBlock(W42BlkList *l, W42MemBlk *blk, W42MemBlk *prev);
W42MemBlk *InitMBlock(UnkRegion_020c0490 *r, u16 sig);
void MIi_CpuClear32(u32 val, void *dst, u32 size);

static inline u32 PtrDiff(const void *a, const void *b) {
    return (u32)b - (u32)a;
}

static inline void SetAttr(u16 *attr, u32 mask, u32 v) {
    *attr &= ~mask;
    *attr |= v;
}

typedef struct {
    u32 opt : 8;
    u32 rest : 24;
} UnkHeapAttr_020c0490;

static inline u16 HeapOpt(W42ExpHead *e) {
    return (u16)((UnkHeapAttr_020c0490 *)((u8 *)e - 4))->opt;
}

void *AllocUsedBlockFromFreeBlock(W42ExpHead *e, W42MemBlk *blk, void *addr, u32 size, u16 dir) {
    UnkRegion_020c0490 lo;
    UnkRegion_020c0490 hi;
    UnkRegion_020c0490 used;
    W42MemBlk *prev;
    W42MemBlk *nb;

    GetRegionOfMBlock(&lo, blk);
    hi.end = lo.end;
    hi.start = (void *)(size + (u32)addr);
    lo.end = (u8 *)addr - sizeof(W42MemBlk);

    prev = RemoveMBlock(&e->freeList, blk);

    if (PtrDiff(lo.start, lo.end) < sizeof(W42MemBlk) + 4) {
        lo.end = lo.start;
    } else {
        prev = InsertMBlock(&e->freeList, InitMBlock(&lo, 0x4652), prev);
    }

    if (PtrDiff(hi.start, hi.end) < sizeof(W42MemBlk) + 4) {
        hi.start = hi.end;
    } else {
        InsertMBlock(&e->freeList, InitMBlock(&hi, 0x4652), prev);
    }

    {
        u32 n = PtrDiff(lo.end, hi.start);
        if (HeapOpt(e) & 1) {
            MIi_CpuClear32(0, lo.end, n);
        }
    }

    used.start = (u8 *)addr - sizeof(W42MemBlk);
    used.end = hi.start;
    nb = InitMBlock(&used, 0x5544);
    SetAttr(&nb->attr, 0x8000, (dir & 1) << 15);
    SetAttr(&nb->attr, 0x7f00, ((u16)PtrDiff(lo.end, nb) & 0x7f) << 8);
    SetAttr(&nb->attr, 0xff, (u8)e->group);
    InsertMBlock(&e->usedList, nb, e->usedList.tail);
    return addr;
}

#pragma thumb reset
