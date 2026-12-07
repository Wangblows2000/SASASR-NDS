#include <nitro/types.h>
#include "w9/heap.h"

#pragma thumb on

void *func_0203803c(u32 tag, u32 size) {
    if (data_02114f5c.topMode) {
        W9Heap *h = &data_02114fa8;
        W9TBlk *old = (W9TBlk *)h->top;
        size = ((size + 0x1f) & ~0x1f) + 0x10;
        h->top = (u8 *)old - size;
        ((W9TBlk *)h->top)->prev = (u8 *)old;
        ((W9TBlk *)h->top)->heap = h;
        ((W9TBlk *)h->top)->magic = W9_HEAP_TOP_MAGIC;
        ((W9TBlk *)h->top)->tag = tag;
        data_02114f5c.count++;
        return h->top + 0x10;
    } else {
        W9Heap *h;
        W9Blk *b;
        W9Blk *n;
        void *ret;
        size = (size + 3) & ~3;
        h = &data_02114f98[data_02114f78[data_02114f5c.sp]];
        b = h->cur;
        ret = b + 1;
        n = (W9Blk *)((u8 *)ret + size);
        while ((u8 *)(n + 1) >= h->base + h->size) {
        }
        b->used = tag;
        n->heap = h;
        n->prev = b;
        n->next = 0;
        n->used = 0;
        n->magic = W9_HEAP_BLK_MAGIC;
        b->next = n;
        h->cur = n;
        return ret;
    }
}

#pragma thumb reset
