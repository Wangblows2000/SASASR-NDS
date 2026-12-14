#include <nitro/types.h>

#pragma thumb on

void func_0200d374(char *base, u32 n, u32 size, s32 (*cmp)(const void *, const void *)) {
    u32 total;
    u32 h;
    u32 step;
    u32 i;
    u32 j;
    char *a;
    char *b;
    u32 k;
    char t;

    total = size * n;
    h = 0;
    h += 1;
    while (h < n) {
        h = h * 3 + 1;
    }
    while ((h /= 3) != 0) {
        step = size * h;
        for (i = step; i < total; i += size) {
            j = i - step;
            for (;;) {
                a = base + j;
                b = a + step;
                if (cmp(a, b) <= 0) {
                    break;
                }
                k = size;
                do {
                    t = *a;
                    *a++ = *b;
                    *b++ = t;
                } while (--k != 0);
                if (j < step) {
                    break;
                }
                j -= step;
            }
        }
    }
}

#pragma thumb reset
