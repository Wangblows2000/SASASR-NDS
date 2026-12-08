#include <nitro/types.h>
#include <w33/darr.h>

#pragma thumb on

void func_0209aed4(W33Arr *a, const void *elem, W33Cmp cmp) {
    s32 found;
    u8 *p = func_0209b09c(elem, a->list, a->count, a->elemSize, cmp, &found);
    func_0209ae88(a, elem, (s32)(p - (u8 *)a->list) / a->elemSize);
}

#pragma thumb reset
