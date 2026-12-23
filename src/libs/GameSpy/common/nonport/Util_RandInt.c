#include <nitro/types.h>

#pragma thumb on

u32 longrand(void);

u32 Util_RandInt(u32 lo, u32 hi) {
    u32 range = hi - lo;
    u32 r;
    if (range == 0) {
        return lo;
    }
    r = longrand() % range;
    return r + lo;
}

#pragma thumb reset
