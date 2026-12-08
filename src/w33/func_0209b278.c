#include <nitro/types.h>
#include <w33/darr.h>

#pragma thumb on

void func_0209b278(W33Tab *t, void (*fn)(void *, void *), void *arg) {
    s32 i;
    for (i = 0; i < t->nbuckets; i++) {
        func_0209aff8(t->buckets[i], fn, arg);
    }
}

#pragma thumb reset
