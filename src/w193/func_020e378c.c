#include <nitro/types.h>

#pragma thumb on

u32 func_020e378c(const char *s) {
    const u8 *p = (const u8 *)s;
    u32 n = (u32)-1;

    do {
        n++;
    } while (*p++);
    return n;
}

#pragma thumb reset
