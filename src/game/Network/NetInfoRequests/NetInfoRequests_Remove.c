#include <nitro/types.h>

#pragma thumb on

static inline s32 popcnt(u32 x)
{
    s32 n = 0;
    while (x != 0) {
        n++;
        x &= x - 1;
    }
    return n;
}

void NetInfoRequests_Remove(u32 *o, u32 idx, u32 bits)
{
    o[4] -= popcnt(bits & o[idx]);
    o[idx] &= ~bits;
}

#pragma thumb reset
