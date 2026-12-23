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

void NetInfoRequests_ClearPlayer(u32 *o, u32 idx)
{
    o[4] -= popcnt(o[idx]);
    o[idx] = 0;
}

#pragma thumb reset
