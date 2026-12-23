#include <nitro/types.h>
#include "libs/NitroSystem/fnd/expheap.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSystem/fnd/heapcommon.h"

typedef struct UnkHeapAttr_020c0490 UnkHeapAttr_020c0490;
typedef struct UnkStruct_020c0784_ext UnkStruct_020c0784_ext;

struct UnkHeapAttr_020c0490 {
    u32 opt : 8;
    u32 rest : 24;
};

struct UnkStruct_020c0784_ext {
    u8 pad[0x10];
    u16 groupId;
};

#pragma thumb on

static inline void *PtrAdd(void *p, u32 n) {
    return (void *)((u32)p + n);
}

static inline void *PtrSub(void *p, u32 n) {
    return (void *)((u32)p - n);
}

static inline u16 BlockAlign(const NNSiFndExpHeapMBlockHead *h) {
    return (u16)((h->attribute >> 8) & 0x7f);
}

static inline void *BlockData(NNSiFndExpHeapMBlockHead *h) {
    return PtrAdd(h, sizeof(NNSiFndExpHeapMBlockHead));
}

static inline void *BlockEnd(NNSiFndExpHeapMBlockHead *h) {
    return (void *)(h->blockSize + (u32)BlockData(h));
}

void GetRegionOfMBlock(NNSiMemRegion *out, NNSiFndExpHeapMBlockHead *h) {
    out->start = PtrSub(h, BlockAlign(h));
    out->end = BlockEnd(h);
}

s32 RemoveMBlock(u8 *p0, u8 *p1) {
    u32 t0 = *(u32 *)((u8 *)p1 + 0x8);
    u32 t1 = *(u32 *)((u8 *)p1 + 0xc);
    if (t0 != 0) {
        *(u32 *)((u8 *)t0 + 0xc) = t1;
    } else {
        *(u32 *)p0 = t1;
    }
    if (t1 != 0) {
        *(u32 *)((u8 *)t1 + 0x8) = t0;
    } else {
        *(u32 *)((u8 *)p0 + 0x4) = t0;
    }
    return t0;
}

s32 InsertMBlock(u8 *p0, u8 *p1, u8 *p2) {
    *(u32 *)((u8 *)p1 + 0x8) = (u32)p2;
    s32 v0;
    if ((s32)p2 != 0) {
        s32 t1 = *(u32 *)((u8 *)p2 + 0xc);
        *(u32 *)((u8 *)p2 + 0xc) = (u32)p1;
        v0 = t1;
    } else {
        s32 t2 = *(u32 *)p0;
        *(u32 *)p0 = (u32)p1;
        v0 = t2;
    }
    *(u32 *)((u8 *)p1 + 0xc) = v0;
    if (v0 != 0) {
        *(u32 *)((u8 *)v0 + 0x8) = (u32)p1;
    } else {
        *(u32 *)((u8 *)p0 + 0x4) = (u32)p1;
    }
    return (s32)p1;
}

static inline u32 PtrDiff(const void *a, const void *b) {
    return (u32)b - (u32)a;
}

NNSiFndExpHeapMBlockHead *InitMBlock(const NNSiMemRegion *r, u16 v) {
    NNSiFndExpHeapMBlockHead *h = (NNSiFndExpHeapMBlockHead *)r->start;
    h->signature = v;
    h->attribute = 0;
    h->blockSize = PtrDiff(PtrAdd(h, sizeof(NNSiFndExpHeapMBlockHead)), r->end);
    h->pMBHeadPrev = 0;
    h->pMBHeadNext = 0;
    return h;
}

#pragma thumb reset

/* intrusive doubly-linked list (link embedded at linkOfs in each object) */

#define W42_LINK(l, o) ((W42Link *)((u8 *)(o) + (l)->linkOfs))

#pragma thumb on
UnkExpHeap_020c0444 *InitExpHeap(UnkExpHeap_020c0444 *h, u32 end, u16 opt) {
    UnkExpHead_020c0444 *e = &h->exp;
    NNSiMemRegion r;
    void *blk;
    NNSi_FndInitHeapHead((W42HeapHead_NNSi_FndInitHeapHead *)&h->head, 0x45585048, (u32)(e + 1), end, opt);
    e->attr.word = 0;
    e->group = 0;
    e->attr.bits.mode = 0;
    r.start = (void *)h->head.start;
    r.end = (void *)h->head.end;
    blk = InitMBlock(&r, 0x4652);
    e->freeList.head = blk;
    e->freeList.tail = blk;
    e->usedList.head = NULL;
    e->usedList.tail = NULL;
    return h;
}
#pragma thumb reset

/* header prototype takes s32 dir; the target reads dir as a u16 stack arg */
#define AllocUsedBlockFromFreeBlock func_020c0490_hdr_proto

#undef AllocUsedBlockFromFreeBlock

#pragma thumb on

static inline void SetAttr(u16 *attr, u32 mask, u32 v) {
    *attr &= ~mask;
    *attr |= v;
}

static inline u16 HeapOpt(NNSiFndExpHeapHead *e) {
    return (u16)((UnkHeapAttr_020c0490 *)((u8 *)e - 4))->opt;
}

void *AllocUsedBlockFromFreeBlock(NNSiFndExpHeapHead *e, NNSiFndExpHeapMBlockHead *blk, void *addr, u32 size, u16 dir) {
    NNSiMemRegion lo;
    NNSiMemRegion hi;
    NNSiMemRegion used;
    NNSiFndExpHeapMBlockHead *prev;
    NNSiFndExpHeapMBlockHead *nb;

    GetRegionOfMBlock(&lo, blk);
    hi.end = lo.end;
    hi.start = (void *)(size + (u32)addr);
    lo.end = (u8 *)addr - sizeof(NNSiFndExpHeapMBlockHead);

    prev = (NNSiFndExpHeapMBlockHead *)RemoveMBlock((u8 *)&e->mbFreeList, (u8 *)blk);

    if (PtrDiff(lo.start, lo.end) < sizeof(NNSiFndExpHeapMBlockHead) + 4) {
        lo.end = lo.start;
    } else {
        prev = (NNSiFndExpHeapMBlockHead *)InsertMBlock((u8 *)&e->mbFreeList, (u8 *)InitMBlock(&lo, 0x4652), (u8 *)prev);
    }

    if (PtrDiff(hi.start, hi.end) < sizeof(NNSiFndExpHeapMBlockHead) + 4) {
        hi.start = hi.end;
    } else {
        InsertMBlock((u8 *)&e->mbFreeList, (u8 *)InitMBlock(&hi, 0x4652), (u8 *)prev);
    }

    {
        u32 n = PtrDiff(lo.end, hi.start);
        if (HeapOpt(e) & 1) {
            MIi_CpuClear32(0, lo.end, n);
        }
    }

    used.start = (u8 *)addr - sizeof(NNSiFndExpHeapMBlockHead);
    used.end = hi.start;
    nb = InitMBlock(&used, 0x5544);
    SetAttr(&nb->attribute, 0x8000, (dir & 1) << 15);
    SetAttr(&nb->attribute, 0x7f00, ((u16)PtrDiff(lo.end, nb) & 0x7f) << 8);
    SetAttr(&nb->attribute, 0xff, (u8)e->groupID);
    InsertMBlock((u8 *)&e->mbUsedList, (u8 *)nb, (u8 *)e->mbUsedList.tail);
    return addr;
}

#pragma thumb reset

static inline u16 GetMode_020c058c(W42ExpHead *e) {
    return e->attr.word & 1;
}

#pragma thumb on
void *AllocFromHead_expheap(W42ExpHead *heap, u32 size, s32 align) {
    s32 firstFit;
    NNSiFndExpHeapMBlockHead *found;
    void *bestAddr;
    NNSiFndExpHeapMBlockHead *blk;
    u32 best;
    W42ExpHead *e;
    e = (W42ExpHead *)((u8 *)heap + 0x24);
    firstFit = (GetMode_020c058c(e) == 0);
    found = NULL;
    best = 0xffffffff;
    bestAddr = NULL;
    for (blk = e->freeList.head; blk != NULL; blk = blk->pMBHeadNext) {
        u8 *body = (u8 *)(blk + 1);
        u8 *addr = (u8 *)(((align - 1) + (u32)body) & ~(align - 1));
        u32 need = size + (addr - body);
        if (blk->blockSize >= need && best > blk->blockSize) {
            best = blk->blockSize;
            found = blk;
            bestAddr = addr;
            if (firstFit != 0 || best == size)
                break;
        }
    }
    if (found != NULL)
        return ((void *(*)(W42ExpHead *, NNSiFndExpHeapMBlockHead *, void *, u32, s32))AllocUsedBlockFromFreeBlock)(e, found, bestAddr, size, 0);
    return NULL;
}
#pragma thumb reset

static inline u16 GetMode_020c060c(W42ExpHead *e) {
    return e->attr.word & 1;
}

#pragma thumb on
void *AllocFromTail_expheap(W42ExpHead *e, u32 size, s32 align) {
    s32 firstFit;
    NNSiFndExpHeapMBlockHead *found;
    void *bestAddr;
    NNSiFndExpHeapMBlockHead *blk;
    u32 best;
    e = (W42ExpHead *)((u8 *)e + 0x24);
    firstFit = (GetMode_020c060c(e) == 0);
    found = NULL;
    best = 0xffffffff;
    bestAddr = NULL;
    for (blk = e->freeList.tail; blk != NULL; blk = blk->pMBHeadPrev) {
        u8 *body = (u8 *)(blk + 1);
        u8 *addr = (u8 *)((blk->blockSize + (u32)body - size) & ~(align - 1));
        if ((s32)(addr - body) >= 0 && best > blk->blockSize) {
            best = blk->blockSize;
            found = blk;
            bestAddr = addr;
            if (firstFit != 0 || best == size)
                break;
        }
    }
    if (found != NULL)
        return AllocUsedBlockFromFreeBlock((NNSiFndExpHeapHead *)e, found, bestAddr, size, 1);
    return NULL;
}
#pragma thumb reset

static inline void *GetBody_020c0684(NNSiFndExpHeapMBlockHead *b) {
    return (u8 *)b + sizeof(NNSiFndExpHeapMBlockHead);
}

static inline void *GetEnd_020c0684(NNSiFndExpHeapMBlockHead *b) {
    return (void *)((u32)GetBody_020c0684(b) + b->blockSize);
}

#pragma thumb on
BOOL RecycleRegion(NNSiFndExpHeapHead *e, const NNSiMemRegion *r) {
    NNSiMemRegion reg;
    NNSiFndExpHeapMBlockHead *prev;
    NNSiFndExpHeapMBlockHead *blk;

    reg = *r;
    prev = NULL;
    for (blk = e->mbFreeList.head; blk != NULL; blk = blk->pMBHeadNext) {
        if ((void *)blk < r->start) {
            prev = blk;
            continue;
        }
        if ((void *)blk == r->end) {
            reg.end = GetEnd_020c0684(blk);
            RemoveMBlock((u8 *)e, (u8 *)blk);
        }
        break;
    }
    if (prev != NULL && GetEnd_020c0684(prev) == r->start) {
        reg.start = prev;
        prev = (NNSiFndExpHeapMBlockHead *)RemoveMBlock((u8 *)e, (u8 *)prev);
    }
    if ((u32)reg.end - (u32)reg.start < 0x10)
        return FALSE;
    InsertMBlock((u8 *)e, (u8 *)InitMBlock(&reg, 0x4652), (u8 *)prev);
    return TRUE;
}

void *NNS_FndCreateExpHeapEx(void *start, u32 size, u16 opt) {
    u32 end = (size + (u32)start) & ~3;
    start = (void *)(((u32)start + 3) & ~3);
    if ((u32)start > end || end - (u32)start < 0x4c)
        return NULL;
    return InitExpHeap(start, end, opt);
}

void NNS_FndDestroyExpHeap(void) {
    ((s32 (*)())NNSi_FndFinalizeHeap)();
}

void *NNS_FndAllocFromExpHeapEx(void *heap, u32 size, s32 align) {
    if (size == 0)
        size = 1;
    size = (size + 3) & ~3;
    if (align >= 0)
        return AllocFromHead_expheap(heap, size, align);
    return AllocFromTail_expheap(heap, size, -align);
}

void NNS_FndFreeToExpHeap(void *heap, void *mem) {
    NNSiFndExpHeapHead *e = (NNSiFndExpHeapHead *)((u8 *)heap + 0x24);
    NNSiFndExpHeapMBlockHead *blk = (NNSiFndExpHeapMBlockHead *)((u8 *)mem - 0x10);
    NNSiMemRegion r;
    GetRegionOfMBlock(&r, blk);
    RemoveMBlock((u8 *)&e->mbUsedList, (u8 *)blk);
    RecycleRegion(e, &r);
}

static inline UnkStruct_020c0784_ext *HeapExt(void *heap) {
    return (UnkStruct_020c0784_ext *)((u32)heap + 0x24);
}

u16 NNS_FndSetGroupIDForExpHeap(void *heap, u16 id) {
    UnkStruct_020c0784_ext *ext = HeapExt(heap);
    u16 old = ext->groupId;
    ext->groupId = id;
    return old;
}

#pragma thumb reset

