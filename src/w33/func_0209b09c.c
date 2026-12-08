#include <nitro/types.h>
#include <w33/darr.h>

#pragma thumb on

void *func_0209b09c(const void *key, void *base, s32 n, s32 size, W33Cmp cmp, s32 *found) {
    s32 lo = 0;
    s32 hi = n - 1;
    s32 mid;
    s32 c;
    *found = 0;
    while (lo <= hi) {
        mid = (lo + hi) >> 1;
        c = cmp((u8 *)base + mid * size, key);
        if (c == 0) {
            *found = 1;
        }
        if (c < 0) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return (u8 *)base + lo * size;
}

#pragma thumb reset
