#include <nitro/types.h>

#pragma thumb on

char *func_020e397c(const char *s, int c) {
    const u8 *p = (const u8 *)s;
    const u8 *last = 0;
    u8 ch = (u8)c;
    u8 x;

    while ((x = *p++) != 0) {
        if (x == ch) {
            last = p - 1;
        }
    }
    if (last) {
        return (char *)last;
    }
    if (ch) {
        return 0;
    }
    return (char *)(p - 1);
}

#pragma thumb reset
