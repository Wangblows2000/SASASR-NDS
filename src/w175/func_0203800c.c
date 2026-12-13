#include <nitro/types.h>
#include "w9/heap.h"

#pragma thumb on
void func_0203800c(s32 i)
{
    W9Blk *b;
    data_02114f98[i].cur = (W9Blk *)data_02114f98[i].base;
    b = (W9Blk *)data_02114f98[i].base;
    b->heap = &data_02114f98[i];
    b->prev = NULL;
    b->next = NULL;
    b->used = 0;
    b->magic = W9_HEAP_BLK_MAGIC;
}
#pragma thumb reset
