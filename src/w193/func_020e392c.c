#include <nitro/types.h>

#pragma thumb on

int func_020e392c(const char *a, const char *b, u32 n) {
    const u8 *p = (const u8 *)a;
    const u8 *q = (const u8 *)b;
    u8 c1;
    u8 c2;

    if (n) {
        do {
            c2 = *q++;
            c1 = *p++;
            if (c1 != c2) {
                return c1 - c2;
            }
            if (!c1) {
                break;
            }
        } while (--n);
    }
    return 0;
}

#pragma thumb reset
