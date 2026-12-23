#include <nitro/types.h>
#include "w9/heap.h"

#pragma thumb on
void Heap_Reset(s32 i)
{
    W9Blk *b;
    gHeaps[i].cur = (W9Blk *)gHeaps[i].base;
    b = (W9Blk *)gHeaps[i].base;
    b->heap = &gHeaps[i];
    b->prev = NULL;
    b->next = NULL;
    b->used = 0;
    b->magic = W9_HEAP_BLK_MAGIC;
}
#pragma thumb reset
