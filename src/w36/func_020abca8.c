#include <nitro/types.h>

#pragma thumb on

char *func_020e3a28(const char *s, const char *sub);
u32 func_020e378c(const char *s);

BOOL func_020abca8(const char *src, const char *key, char *dst, int n) {
    int i = 0;
    char term = key[i];
    char *f = func_020e3a28(src, key);
    char *p;
    char c;
    if (f == 0) {
        return i;
    }
    p = f + func_020e378c(key);
    while (i < n - 1 && (c = p[i]) != 0 && c != term) {
        dst[i] = c;
        i++;
    }
    dst[i] = 0;
    return TRUE;
}

#pragma thumb reset
