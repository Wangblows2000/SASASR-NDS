#include <nitro/types.h>
#include <w33/darr.h>

#pragma thumb on

void *func_0209b2a0(W33Tab *t, s32 (*fn)(void *, void *), void *arg) {
    s32 i;
    void *p;
    for (i = 0; i < t->nbuckets; i++) {
        p = func_0209b018(t->buckets[i], fn, arg);
        if (p != NULL) {
            return p;
        }
    }
    return NULL;
}

#pragma thumb reset
