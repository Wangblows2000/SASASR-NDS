#include <nitro/types.h>
#include <w33/darr.h>

#pragma thumb on

W33Tab *func_0209b104(s32 elemSize, s32 nbuckets, s32 growBy, W33Hash hash, W33Cmp cmp, W33ElemFree elemFree) {
    W33Tab *t = func_0209c67c(sizeof(W33Tab));
    s32 i;
    t->buckets = func_0209c67c(nbuckets * sizeof(W33Arr *));
    for (i = 0; i < nbuckets; i++) {
        t->buckets[i] = func_0209adf8(elemSize, growBy, elemFree);
    }
    t->nbuckets = nbuckets;
    t->elemFree = elemFree;
    t->cmp = cmp;
    t->hash = hash;
    return t;
}

#pragma thumb reset
