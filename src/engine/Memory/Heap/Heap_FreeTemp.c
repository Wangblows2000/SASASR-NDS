#include <nitro/types.h>
#include "w9/heap.h"

#pragma thumb on

/* same helper as in Heap_Free */
static inline void ResetTop_020382b0(W9Heap *hp) {
    u32 *w = (u32 *)hp;
    w[2] = w[0] + w[3];
}

void Heap_FreeTemp(void *self, void *ptr) {
    W9TBlk *t;
    W9TBlk *b;
    W9Heap *h;

    b = (W9TBlk *)ptr - 1;
    ((W9TBlk *)ptr - 1)->tag = 0;
    h = b->heap;
    if (gHeapState.count != 0) gHeapState.count--;
    if ((u8 *)b == b->heap->top) b->heap->top = b->prev;
    if (gHeapState.count == 0) {
        ResetTop_020382b0(&gTempHeap);
        gHeapState.count = 0;
    } else {
        while ((t = (W9TBlk *)h->top)->tag == 0 && (u8 *)t != h->base + h->size) {
            h->top = t->prev;
        }
    }
}

#pragma thumb reset
