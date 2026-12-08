#include <nitro/types.h>
#include <w33/darr.h>

#pragma thumb on

void *func_0209b060(const void *key, void *base, s32 n, s32 size, W33Cmp cmp) {
    s32 i;
    s32 off;
    for (i = 0; i < n; i++) {
        off = size * i;
        if (cmp(key, (u8 *)base + off) == 0) {
            return (u8 *)base + off;
        }
    }
    return NULL;
}

#pragma thumb reset
