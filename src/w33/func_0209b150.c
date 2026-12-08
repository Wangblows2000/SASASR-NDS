#include <nitro/types.h>
#include <w33/darr.h>

#pragma thumb on

void func_0209b150(W33Tab *t) {
    s32 i;
    if (t != NULL) {
        for (i = 0; i < t->nbuckets; i++) {
            func_0209ae30(t->buckets[i]);
        }
        func_0209c69c(t->buckets);
        func_0209c69c(t);
    }
}

#pragma thumb reset
