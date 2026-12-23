#include <nitro/types.h>
#include <w33/darr.h>

#pragma thumb on

W33Arr *ArrayNew(s32 elemSize, s32 growBy, W33ElemFree elemFree) {
    W33Arr *a = gsimalloc(sizeof(W33Arr));
    if (growBy == 0) {
        growBy = 8;
    }
    a->count = 0;
    a->capacity = growBy;
    a->elemSize = elemSize;
    a->growBy = growBy;
    a->elemFree = elemFree;
    if (growBy) { a->list = gsimalloc(growBy * a->elemSize); } else { a->list = NULL; }
    return a;
}

#pragma thumb reset
