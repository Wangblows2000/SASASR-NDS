// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Memory/BlockHeap.h"
#include "libs/MSL/common/printf.h"

typedef struct UnkBuf_0205e880 UnkBuf_0205e880;
typedef struct UnkHdr_0205e95c UnkHdr_0205e95c;
typedef struct UnkVisitor_0205e880 UnkVisitor_0205e880;

struct UnkBuf_0205e880 {
    u8 data[0x18];
};

struct UnkVisitor_0205e880 {
    void *vtbl;
};

struct UnkHdr_0205e95c {
    u8 *end;
    u32 f4;
};

extern "C" void _ZdlPv(void *p);

#pragma thumb on

void BlockHeapVisitor_dtor(void) {
}

void BlockHeapVisitor_OnStats(void) {
}

s32 BlockHeapVisitor_VisitBlock(void) {
    return 1;
}

s32 BlockHeapVisitor_unk_0205e594(void) {
    return 1;
}

s32 BlockHeapVisitor_deletingDtor(s32 p0) {
    _ZdlPv((void *)p0);
    return (s32)p0;
}

void BlockHeap_Init(BlockHeap *p, u32 start, u32 size) {
    BlockHeapBlock *a;
    BlockHeapBlock *b;
    p->base = (void *)start;
    a = (BlockHeapBlock *)((start + 7) & ~7);
    p->sentinel = (BlockHeapBlock *)((start + size - 0x10) & ~7);
    p->sentinel->next = a;
    p->sentinel->prevAndFree = (u32)a;
    p->sentinel->nextFree = a;
    p->sentinel->prevFree = a;
    b = p->sentinel;
    a->next = b;
    a->prevAndFree = (u32)p->sentinel;
    a->nextFree = p->sentinel;
    a->prevFree = p->sentinel;
    p->size = (u32)b - (u32)a;
}

#pragma thumb reset

/* Simple first-fit block heap (0x0205e5a4..0x0205e73c).
 * Block header 0x10 bytes: next physical block, prev physical block | free bit,
 * free-list next/prev. Heap object: sentinel block at +0x10, base +0x14, size +0x18. */

#pragma thumb on

void *BlockHeap_Alloc(BlockHeap *h, u32 size) {
    BlockHeapBlock *b;
    BlockHeapBlock *nb;
    BlockHeapBlock *n;
    u8 *data;
    size = (size + 7) & ~7;
    for (b = h->sentinel->nextFree; b != h->sentinel; b = b->nextFree) {
        if (size <= (u32)b->next - (u32)((u8 *)b + 8)) {
            break;
        }
    }
    if (b != h->sentinel) {
        data = (u8 *)b + 8;
        n = b->next;
        if ((u32)n - (u32)data - size <= 0x10) {
            b->prevFree->nextFree = b->nextFree;
            b->nextFree->prevFree = b->prevFree;
            b->prevAndFree &= ~1;
            return data;
        }
        nb = (BlockHeapBlock *)(data + size);
        nb->next = n;
        n->prevAndFree = (n->prevAndFree & 1) | (u32)nb;
        nb->prevAndFree = (u32)b | 1;
        ((BlockHeapBlock *)(nb->prevAndFree & ~1))->next = nb;
        nb->nextFree = b->nextFree;
        nb->nextFree->prevFree = nb;
        nb->prevFree = b->prevFree;
        nb->prevFree->nextFree = nb;
        b->prevAndFree &= ~1;
        return data;
    }
    return NULL;
}

void *BlockHeap_unk_0205e660(BlockHeap *h, u32 size) {
    return BlockHeap_Alloc(h, size);
}

void *BlockHeap_unk_0205e668(BlockHeap *h, u32 size) {
    return BlockHeap_Alloc(h, size);
}

void *BlockHeap_unk_0205e670(BlockHeap *h, u32 size) {
    return BlockHeap_Alloc(h, size);
}

void *BlockHeap_unk_0205e678(BlockHeap *h, u32 size) {
    return BlockHeap_Alloc(h, size);
}

void *BlockHeap_unk_0205e680(BlockHeap *h, u32 size) {
    return BlockHeap_Alloc(h, size);
}

#pragma thumb reset

/* Simple first-fit block heap (0x0205e5a4..0x0205e73c).
 * Block header 0x10 bytes: next physical block, prev physical block | free bit,
 * free-list next/prev. Heap object: sentinel block at +0x10, base +0x14, size +0x18. */

#pragma thumb on

void BlockHeap_Free(BlockHeap *h, void *ptr) {
    BlockHeapBlock *b;
    BlockHeapBlock *next;
    BlockHeapBlock *p;
    BlockHeapBlock *n;
    u32 flags;
    BlockHeapBlock *prev;
    if (ptr == NULL) {
        return;
    }
    b = (BlockHeapBlock *)((u8 *)ptr - 8);
    next = b->next;
    flags = 0;
    if (next->prevAndFree & 1) {
        flags |= 1;
    }
    prev = (BlockHeapBlock *)(b->prevAndFree & ~1);
    if (prev->prevAndFree & 1) {
        flags |= 2;
    }
    switch (flags) {
    case 0:
        p = h->sentinel;
        for (n = p->nextFree; n != h->sentinel && n < b; n = n->nextFree) {
            p = n;
        }
        b->prevFree = p;
        p->nextFree = b;
        b->nextFree = n;
        n->prevFree = b;
        b->prevAndFree |= 1;
        break;
    case 1:
        b->prevFree = next->prevFree;
        b->prevFree->nextFree = b;
        b->nextFree = next->nextFree;
        b->nextFree->prevFree = b;
        n = next->next;
        b->next = n;
        n->prevAndFree = (n->prevAndFree & 1) | (u32)b;
        b->prevAndFree |= 1;
        break;
    case 2:
        prev->next = next;
        next->prevAndFree = (next->prevAndFree & 1) | (u32)prev;
        break;
    case 3:
        n = next->next;
        prev->next = n;
        n->prevAndFree = (n->prevAndFree & 1) | (u32)prev;
        prev->nextFree = next->nextFree;
        prev->nextFree->prevFree = prev;
        break;
    }
}

s32 BlockHeap_Realloc(s32 p0, s32 p1) {
    return (s32)p1;
}

extern "C" {

static inline u32 BlkSize_0205e744(BlockHeapBlock *b) {
    return (u8 *)b->next - (u8 *)b;
}

static inline BOOL IsUsed_0205e744(BlockHeapBlock *b) {
    if (b->prevAndFree & 1) {
        return TRUE;
    }
    return FALSE;
}

BOOL BlockHeap_Check(UnkHeap_0205e744 *h) {
    BlockHeapBlock *n;
    BlockHeapBlock *pb;
    BlockHeapBlock *prevFree;
    u8 *end;
    u32 size;
    u32 total;
    BlockHeapBlock *b;
    BlockHeapBlock *fr;
    BlockHeapBlock *sent;
    sent = h->sent;
    b = sent->next;
    fr = sent->nextFree;
    pb = sent;
    prevFree = sent;
    total = 0;
    size = h->size;
    end = h->base + size - 8;
    for (; b != sent; pb = b, b = n) {
        u32 sz;
        u32 prev;
        n = b->next;
        sz = BlkSize_0205e744(b);
        total += sz;
        if (n != sent) {
            if ((u32)n < *(u32 *)((u8 *)h + 0x14) || (u8 *)n > end) {
                printf(data_0210a4f4);
                return FALSE;
            }
            if (n < b) {
                printf(data_0210a4f4);
                return FALSE;
            }
            if ((u32)n - (u32)b != sz) {
                printf(data_0210a4f4);
                return FALSE;
            }
        }
        prev = b->prevAndFree;
        if ((prev & ~1) != (u32)pb) {
            printf(data_0210a4f4);
            return FALSE;
        }
        if (fr != sent && b > fr) {
            printf(data_0210a4f4);
            return FALSE;
        }
        if (b == fr) {
            if (!IsUsed_0205e744(fr)) {
                printf(data_0210a4f4);
                return FALSE;
            }
            if (fr->prevFree != prevFree) {
                printf(data_0210a4f4);
                return FALSE;
            }
            prevFree = fr;
            fr = fr->nextFree;
        } else if (prev & 1) {
            printf(data_0210a4f4);
            return FALSE;
        }
    }
    if ((u32)pb != (sent->prevAndFree & ~1)) {
        printf(data_0210a4f4);
        return FALSE;
    }
    if (prevFree != sent->prevFree) {
        printf(data_0210a4f4);
        return FALSE;
    }
    if (total != size) {
        printf(data_0210a4f4);
        return FALSE;
    }
    return TRUE;
}

}

struct UnkObj_0205e880 {
    virtual void v0(UnkBuf_0205e880 *buf);
    virtual void v1(UnkVisitor_0205e880 *v);
};

extern "C" {

void BlockHeap_Dump(UnkObj_0205e880 *o) {
    UnkBuf_0205e880 buf;
    UnkVisitor_0205e880 v;
    v.vtbl = BlockHeapVisitor_vtable;
    o->v0(&buf);
    ((void (*)(UnkVisitor_0205e880 *, UnkBuf_0205e880 *))BlockHeapVisitor_OnStats)(&v, &buf);
    o->v1(&v);
}

}

#pragma thumb reset

/* Simple first-fit block heap (0x0205e5a4..0x0205e73c).
 * Block header 0x10 bytes: next physical block, prev physical block | free bit,
 * free-list next/prev. Heap object: sentinel block at +0x10, base +0x14, size +0x18. */

#pragma thumb on

struct UnkVisitor_0205e8b0 {
    virtual BOOL v0(BlockInfo *info);
};

extern "C" {

BOOL BlockHeap_Walk(W18BlkHeap *h, UnkVisitor_0205e8b0 *v) {
    char buf[0x400];
    BlockInfo info;
    W18Blk *b;
    for (b = h->sentinel->next; b != h->sentinel; b = b->next) {
        info.block = (BlockHeapBlock *)b;
        info.data = (u8 *)b + 8;
        info.unk_8 = 0;
        info.size = (u32)b->next - (u32)info.data;
        info.unk_11 = 0;
        info.text = buf;
        info.unk_18 = 0;
        info.unk_1c = 0;
        info.unk_20 = 0;
        if (b->prev & 1) {
            info.isUsed = 0;
            sprintf(buf, data_0210a4fc, b, (u32)b->next - (u32)info.data);
            if (!v->v0(&info)) {
                return FALSE;
            }
        } else {
            info.isUsed = 1;
            sprintf(buf, data_0210a50c, b, (u32)b->next - (u32)info.data);
            if (!v->v0(&info)) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

}

BOOL BlockHeap_GetBlockSize(void *o, u8 *p, s32 *out) {
    UnkHdr_0205e95c *h = (UnkHdr_0205e95c *)p - 1;
    *out = h->end - (u8 *)(h + 1);
    return TRUE;
}

s32 BlockHeap_Contains(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x14);
    if ((u32)(s32)p1 >= (u32)t0) {
        if ((u32)(s32)p1 < (u32)(t0 + *(u32 *)((u8 *)p0 + 0x18))) {
            return 1;
        }
    }
    return 0;
}

#pragma thumb reset

/* Simple first-fit block heap (0x0205e5a4..0x0205e73c).
 * Block header 0x10 bytes: next physical block, prev physical block | free bit,
 * free-list next/prev. Heap object: sentinel block at +0x10, base +0x14, size +0x18. */

#pragma thumb on

static inline u32 Size_0205e988(BlockHeapBlock *b) {
    return (u32)b->next - (u32)((u8 *)b + 8);
}

static inline BOOL IsFree_0205e988(BlockHeapBlock *b) {
    return b->prevAndFree & 1;
}

void BlockHeap_GetStats(BlockHeap *h, BlockHeapStats *out) {
    u32 freeTotal = 0;
    u32 usedCount = 0;
    u32 usedTotal = 0;
    u32 maxFree = 0;
    BlockHeapBlock *b;
    u32 sz;
    BlockHeapBlock *s = h->sentinel;
    b = s->next;
    if (b != s) do {
        if (IsFree_0205e988(b)) {
            sz = Size_0205e988(b);
            freeTotal += sz;
            if (sz > maxFree) {
                maxFree = sz;
            }
        } else {
            usedCount++;
            usedTotal += Size_0205e988(b);
        }
        b = b->next;
    } while (b != *(BlockHeapBlock *volatile *)&h->sentinel);
    out->usedBytes = usedTotal;
    out->freeBytes = freeTotal;
    out->largestFree = maxFree;
    out->usedCount = usedCount;
    out->unk_10 = 0;
    out->unk_14 = usedCount;
}

s32 BlockHeap_deletingDtor(s32 p0) {
    _ZdlPv((void *)p0);
    return (s32)p0;
}

#pragma thumb reset

