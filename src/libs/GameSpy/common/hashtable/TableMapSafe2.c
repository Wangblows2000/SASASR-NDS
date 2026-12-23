#include <nitro/types.h>
#include <w33/darr.h>

#pragma thumb on

void *TableMapSafe2(W33Tab *t, s32 (*fn)(void *, void *), void *arg) {
    s32 i;
    void *p;
    for (i = 0; i < t->nbuckets; i++) {
        p = ArrayMapBackwards2(t->buckets[i], fn, arg);
        if (p != NULL) {
            return p;
        }
    }
    return NULL;
}

#pragma thumb reset
