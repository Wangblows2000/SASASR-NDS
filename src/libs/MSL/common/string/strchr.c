#include <nitro/types.h>

#pragma thumb on

char *strchr(const char *s, int c) {
    const u8 *p = (const u8 *)s;
    u8 ch = (u8)c;
    u8 x;

    while ((x = *p++) != 0) {
        if (x == ch) {
            return (char *)(p - 1);
        }
    }
    if (ch) {
        return 0;
    }
    return (char *)(p - 1);
}

#pragma thumb reset
