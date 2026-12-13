#include <nitro/types.h>

#pragma thumb on

char *func_020e3818(char *dst, const char *src, u32 n) {
    u8 *d = (u8 *)dst;
    const u8 *s = (const u8 *)src;

    if (n) {
        do {
            if (!(*d++ = *s++)) {
                while (--n) {
                    *d++ = 0;
                }
                return dst;
            }
        } while (--n);
    }
    return dst;
}

#pragma thumb reset
