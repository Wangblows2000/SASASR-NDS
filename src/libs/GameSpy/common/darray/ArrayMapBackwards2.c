#include <nitro/types.h>
#include <w33/darr.h>

#pragma thumb on

void *ArrayMapBackwards2(W33Arr *a, s32 (*fn)(void *, void *), void *arg) {
    s32 i;
    void *p;
    for (i = a->count - 1; i >= 0; i--) {
        p = ArrayNth(a, i);
        if (fn(p, arg) == 0) {
            return p;
        }
    }
    return NULL;
}

#pragma thumb reset
