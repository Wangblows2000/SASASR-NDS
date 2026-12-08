#include <nitro/types.h>
#include <w33/darr.h>

#pragma thumb on

s32 func_0209b180(W33Tab *t) {
    s32 sum = 0;
    s32 i;
    if (t == NULL) {
        return sum;
    }
    for (i = 0; i < t->nbuckets; i++) {
        sum += func_0209ae5c(t->buckets[i]);
    }
    return sum;
}

#pragma thumb reset
