#include <nitro/types.h>

#pragma thumb on

u32 func_0209c214(void);

u32 func_0209c244(u32 lo, u32 hi) {
    u32 range = hi - lo;
    u32 r;
    if (range == 0) {
        return lo;
    }
    r = func_0209c214() % range;
    return r + lo;
}

#pragma thumb reset
