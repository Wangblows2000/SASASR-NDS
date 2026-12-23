#include <nitro/types.h>
#include <w33/darr.h>

#pragma thumb on

W33Tab *TableNew2(s32 elemSize, s32 nbuckets, s32 growBy, W33Hash hash, W33Cmp cmp, W33ElemFree elemFree) {
    W33Tab *t = gsimalloc(sizeof(W33Tab));
    s32 i;
    t->buckets = gsimalloc(nbuckets * sizeof(W33Arr *));
    for (i = 0; i < nbuckets; i++) {
        t->buckets[i] = ArrayNew(elemSize, growBy, elemFree);
    }
    t->nbuckets = nbuckets;
    t->elemFree = elemFree;
    t->cmp = cmp;
    t->hash = hash;
    return t;
}

#pragma thumb reset
