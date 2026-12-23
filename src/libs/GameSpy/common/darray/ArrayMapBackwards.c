#include <nitro/types.h>
#include <w33/darr.h>

#pragma thumb on

void ArrayMapBackwards(W33Arr *a, void (*fn)(void *, void *), void *arg) {
    s32 i;
    for (i = a->count - 1; i >= 0; i--) {
        fn(ArrayNth(a, i), arg);
    }
}

#pragma thumb reset
