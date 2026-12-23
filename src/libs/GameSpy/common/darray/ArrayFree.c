#include <nitro/types.h>
#include <w33/darr.h>

#pragma thumb on

void ArrayFree(W33Arr *a) {
    s32 i;
    for (i = 0; i < a->count; i++) {
        FreeElement_darray(a, i);
    }
    gsifree(a->list);
    gsifree(a);
}

#pragma thumb reset
