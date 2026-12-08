#include <nitro/types.h>

#pragma thumb on

u32 func_0209c1dc(u32 seed) {
    u32 lo, hi;
    lo = 16807 * (seed & 0xffff);
    hi = 16807 * (seed >> 16);
    lo += (hi & 0x7fff) << 16;
    if (lo > 0x7fffffff) {
        lo = (lo & 0x7fffffff) + 1;
    }
    lo += hi >> 15;
    if (lo > 0x7fffffff) {
        lo = (lo & 0x7fffffff) + 1;
    }
    return lo;
}

#pragma thumb reset
