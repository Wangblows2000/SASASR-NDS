#include <nitro/types.h>

#pragma thumb on

void func_020bcb74(char *dst, const char *src, s32 n) {
    char *start = dst;
    if (*dst != 0) {
        do {
            dst++;
        } while (*dst != 0);
        if (dst - start >= 0xff) return;
        *dst++ = ',';
        *dst++ = ' ';
    }
    while (n-- != 0 && dst - start < 0xff) {
        *dst++ = *src++;
    }
    *dst = 0;
}

#pragma thumb reset
