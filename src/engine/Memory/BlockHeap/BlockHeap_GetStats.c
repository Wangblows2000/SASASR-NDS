#include <nitro/types.h>
#include <w18/blkheap.h>

#pragma thumb on

typedef struct {
    u32 usedTotal;
    u32 freeTotal;
    u32 maxFree;
    u32 usedCount;
    u32 f10;
    u32 f14;
} UnkStats_0205e988;

static inline u32 Size_0205e988(W18Blk *b) {
    return (u32)b->next - (u32)((u8 *)b + 8);
}

static inline BOOL IsFree_0205e988(W18Blk *b) {
    return b->prev & 1;
}

void BlockHeap_GetStats(W18BlkHeap *h, UnkStats_0205e988 *out) {
    u32 freeTotal = 0;
    u32 usedCount = 0;
    u32 usedTotal = 0;
    u32 maxFree = 0;
    W18Blk *b;
    u32 sz;
    W18Blk *s = h->sentinel;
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
    } while (b != *(W18Blk *volatile *)&h->sentinel);
    out->usedTotal = usedTotal;
    out->freeTotal = freeTotal;
    out->maxFree = maxFree;
    out->usedCount = usedCount;
    out->f10 = 0;
    out->f14 = usedCount;
}

#pragma thumb reset
