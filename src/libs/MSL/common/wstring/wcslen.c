#include <nitro/types.h>

#pragma thumb on

u32 wcslen(const u16 *s) {
    u32 n = (u32)-1;

    do {
        n++;
    } while (*s++);
    return n;
}

#pragma thumb reset
