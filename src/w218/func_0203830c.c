#include <nitro/types.h>
#include "w9/heap.h"

#pragma thumb on
#pragma opt_propagation off
void func_0203830c(void)
{
    W9Heap *h = &data_02114fa8;
    h->top = h->base + h->size;
    data_02114f5c.count = 0;
}
#pragma opt_propagation reset
#pragma thumb reset
