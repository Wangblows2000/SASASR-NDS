#include <nitro/types.h>

#pragma thumb on

u32 func_020e4a04(const u16 *s) {
    u32 n = (u32)-1;

    do {
        n++;
    } while (*s++);
    return n;
}

#pragma thumb reset
