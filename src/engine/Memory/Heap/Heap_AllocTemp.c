#include <nitro/types.h>
#include "w9/heap.h"

#pragma thumb on

void *Heap_AllocTemp(u32 tag, u32 size) {
    W9Heap *h = &gTempHeap;
    u8 *old;
    size = ((size + 0x1f) & ~0x1f) + 0x10;
    old = h->top;
    h->top = old - size;
    ((W9TBlk *)h->top)->prev = (u8 *)old;
    ((W9TBlk *)h->top)->heap = h;
    ((W9TBlk *)h->top)->magic = W9_HEAP_TOP_MAGIC;
    ((W9TBlk *)h->top)->tag = tag;
    gHeapState.count++;
    return h->top + 0x10;
}

#pragma thumb reset
