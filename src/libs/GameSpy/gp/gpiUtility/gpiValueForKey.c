#include <nitro/types.h>

#pragma thumb on

char *strstr(const char *s, const char *sub);
u32 strlen(const char *s);

BOOL gpiValueForKey(const char *src, const char *key, char *dst, int n) {
    int i = 0;
    char term = key[i];
    char *f = strstr(src, key);
    char *p;
    char c;
    if (f == 0) {
        return i;
    }
    p = f + strlen(key);
    while (i < n - 1 && (c = p[i]) != 0 && c != term) {
        dst[i] = c;
        i++;
    }
    dst[i] = 0;
    return TRUE;
}

#pragma thumb reset
