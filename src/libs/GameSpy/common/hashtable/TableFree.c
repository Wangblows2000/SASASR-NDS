#include <nitro/types.h>
#include <w33/darr.h>

#pragma thumb on

void TableFree(W33Tab *t) {
    s32 i;
    if (t != NULL) {
        for (i = 0; i < t->nbuckets; i++) {
            ArrayFree(t->buckets[i]);
        }
        gsifree(t->buckets);
        gsifree(t);
    }
}

#pragma thumb reset
