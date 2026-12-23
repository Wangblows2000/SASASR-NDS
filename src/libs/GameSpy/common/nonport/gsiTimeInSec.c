#include <nitro/types.h>

#pragma thumb on

u64 OS_GetTick(void);
u64 _ll_udiv(u64 a, u64 b);

u32 gsiTimeInSec(u32 *out) {
    u32 t = _ll_udiv(OS_GetTick() << 6, 0x1ff6210);
    if (out != 0) {
        *out = t;
    }
    return t;
}

#pragma thumb reset
