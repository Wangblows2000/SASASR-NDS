#include <nitro/types.h>

#pragma thumb on

char *func_020e3a28(const char *s, const char *pat) {
    const u8 *p = (const u8 *)s;
    const u8 *a;
    const u8 *b;
    u8 first;
    u8 c;
    u8 x;
    u8 y;

    if (!pat || !(first = *(const u8 *)pat)) {
        return (char *)s;
    }
    while ((c = *p++) != 0) {
        if (c == first) {
            a = p;
            b = (const u8 *)pat + 1;
            do {
                y = *b++;
                x = *a++;
            } while (x == y && x);
            if (!y) {
                return (char *)(p - 1);
            }
        }
    }
    return 0;
}

#pragma thumb reset
