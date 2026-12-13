#include <nitro/types.h>
#include "w9/heap.h"

#pragma thumb on

static inline void w9_reset(W9Heap *hp) {
    u32 *w = (u32 *)hp;
    w[2] = w[0] + w[3];
}

void func_020380d0(void *self, void *ptr) {
    if (ptr == 0) return;
    if (((u32 *)ptr)[-1] == W9_HEAP_TOP_MAGIC) {
        W9Heap *h;
        W9TBlk *t;
        W9TBlk *b;
        b = (W9TBlk *)ptr - 1;
        ((W9TBlk *)ptr - 1)->tag = 0;
        h = b->heap;
        if (data_02114f5c.count != 0) data_02114f5c.count--;
        if ((u8 *)b == b->heap->top) b->heap->top = b->prev;
        if (data_02114f5c.count == 0) {
w9_reset(&data_02114fa8);
            data_02114f5c.count = 0;
        } else {
            while ((t = (W9TBlk *)h->top)->tag == 0 && (u8 *)t != h->base + h->size) {
                h->top = t->prev;
            }
        }
    } else {
        W9Blk *b = (W9Blk *)ptr - 1;
        W9Blk *p;
        W9Blk *n;
        W9Blk *q;
        W9Blk *cur;
        b->used = 0;
        p = b;
        while ((q = p->prev) != 0 && q->used == 0) p = q;
        n = p->next;
        cur = b->heap->cur;
        while (n != cur && n->used == 0) n = n->next;
        if (n == cur) {
            p->prev = q;
            p->next = 0;
            p->used = 0;
            p->magic = W9_HEAP_BLK_MAGIC;
            b->heap->cur = p;
        }
    }
}

#pragma thumb reset
