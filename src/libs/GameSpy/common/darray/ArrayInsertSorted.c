#include <nitro/types.h>
#include <w33/darr.h>

#pragma thumb on

void ArrayInsertSorted(W33Arr *a, const void *elem, W33Cmp cmp) {
    s32 found;
    u8 *p = mybsearch(elem, a->list, a->count, a->elemSize, cmp, &found);
    ArrayInsertAt(a, elem, (s32)(p - (u8 *)a->list) / a->elemSize);
}

#pragma thumb reset
