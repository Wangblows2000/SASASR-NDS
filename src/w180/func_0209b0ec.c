#include <nitro/types.h>

#pragma thumb on

void *func_0209b104(s32 elemSize, s32 nbuckets, s32 growBy, void *hash, void *cmp, void *elemFree);

void *func_0209b0ec(s32 elemSize, s32 nbuckets, void *hash, void *cmp, void *elemFree) {
    return func_0209b104(elemSize, nbuckets, 4, hash, cmp, elemFree);
}

#pragma thumb reset
