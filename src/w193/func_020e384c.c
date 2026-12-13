#include <nitro/types.h>

#pragma thumb on

char *func_020e384c(char *dst, const char *src) {
    u8 *d = (u8 *)dst;
    const u8 *s = (const u8 *)src;

    while (*d++) {
    }
    d--;
    while ((*d++ = *s++) != 0) {
    }
    return dst;
}

#pragma thumb reset
