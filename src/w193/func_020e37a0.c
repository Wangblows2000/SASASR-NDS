#include <nitro/types.h>

#pragma thumb on

char *func_020e37a0(char *dst, const char *src) {
    u8 *d = (u8 *)dst;
    const u8 *s = (const u8 *)src;
    u32 k = (u32)s & 3;
    u32 n;

    if (((u32)d & 3) == k) {
        if (k) {
            if (!(*d = *s)) {
                return dst;
            }
            for (n = 3 - k; n; n--) {
                if (!(*++d = *++s)) {
                    return dst;
                }
            }
            d++;
            s++;
        }
        {
            u32 *dw = (u32 *)d;
            const u32 *sw = (const u32 *)s;
            u32 w = *sw;

            if (!((w - 0x01010101) & ~w & (0x01010101 << 7))) {
                dw--;
                do {
                    *++dw = w;
                    w = *++sw;
                } while (!((w - 0x01010101) & ~w & (0x01010101 << 7)));
                dw++;
            }
            d = (u8 *)dw;
            s = (const u8 *)sw;
        }
    }
    if (!(*d = *s)) {
        return dst;
    }
    while ((*++d = *++s) != 0) {
    }
    return dst;
}

#pragma thumb reset
