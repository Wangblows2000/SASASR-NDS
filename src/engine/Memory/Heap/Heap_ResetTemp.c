#include <nitro/types.h>
#include "w9/heap.h"

#pragma thumb on
#pragma opt_propagation off
void Heap_ResetTemp(void)
{
    W9Heap *h = &gTempHeap;
    h->top = h->base + h->size;
    gHeapState.count = 0;
}
#pragma opt_propagation reset
#pragma thumb reset
