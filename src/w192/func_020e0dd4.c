#include <nitro/types.h>

extern u8 data_02102d5c[];

#pragma thumb on
static inline int ToLower(int c) {
    return (c < 0 || c >= 0x80) ? c : data_02102d5c[c];
}

int func_020e0dd4(const char *s1, const char *s2, int n) {
    int i;
    u8 c1;
    u8 c2;

    for (i = 0; i < n; i++) {
        c1 = ToLower(*(const u8 *)s1++);
        c2 = ToLower(*(const u8 *)s2++);
        if (c1 < c2) {
            return -1;
        }
        if (c1 > c2) {
            return 1;
        }
        if (c1 == 0) {
            return 0;
        }
    }
    return 0;
}
#pragma thumb reset
