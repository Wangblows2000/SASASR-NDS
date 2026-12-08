#include <nitro/types.h>

#pragma thumb on

u32 func_020bc6ac(u8 *s, u8 **end) {
    u32 v;
    u8 d;
    *end = s;
    v = 0;
    for (;;) {
        d = (u8)(*s - '0');
        if (d > 9) break;
        v = d + v * 10;
        *end = ++s;
    }
    return v;
}

#pragma thumb reset
