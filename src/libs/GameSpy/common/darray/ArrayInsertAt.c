#include <nitro/types.h>
#include <w33/darr.h>

#pragma thumb on

void memmove(void *dst, const void *src, u32 n);

void ArrayInsertAt(W33Arr *a, const void *elem, s32 n) {
    s32 last;
    if (a->count == a->capacity) {
        ArrayGrow_darray(a);
    }
    a->count++;
    last = a->count - 1;
    if (n < last) {
        memmove(ArrayNth(a, n + 1), ArrayNth(a, n), (last - n) * a->elemSize);
    }
    SetElement_darray(a, elem, n);
}

#pragma thumb reset
