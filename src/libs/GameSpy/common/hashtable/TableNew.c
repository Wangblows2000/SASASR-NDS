#include <nitro/types.h>

#pragma thumb on

void *TableNew2(s32 elemSize, s32 nbuckets, s32 growBy, void *hash, void *cmp, void *elemFree);

void *TableNew(s32 elemSize, s32 nbuckets, void *hash, void *cmp, void *elemFree) {
    return TableNew2(elemSize, nbuckets, 4, hash, cmp, elemFree);
}

#pragma thumb reset
