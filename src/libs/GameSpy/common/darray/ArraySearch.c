#include <nitro/types.h>
#include <w33/darr.h>

#pragma thumb on

s32 ArraySearch(W33Arr *a, const void *key, W33Cmp cmp, s32 from, BOOL sorted) {
    s32 found = 1;
    s32 count;
    u8 *p;
    if (a == NULL || (count = a->count) == 0) {
        return -1;
    }
    if (sorted) {
        p = mybsearch(key, ArrayNth(a, from), count - from, a->elemSize, cmp, &found);
    } else {
        p = mylsearch(key, ArrayNth(a, from), count - from, a->elemSize, cmp);
    }
    if (p != NULL && found) {
        return (s32)(p - (u8 *)a->list) / a->elemSize;
    }
    return -1;
}

#pragma thumb reset
