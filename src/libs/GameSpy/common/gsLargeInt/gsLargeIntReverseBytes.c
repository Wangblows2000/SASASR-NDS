#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 len;
    u32 d[64];
} UnkBn_0209d84c;

BOOL gsLargeIntReverseBytes(UnkBn_0209d84c *b) {
    char *s = (char *)b->d;
    char *e = s + b->len * 4 - 1;
    char t;
    if (b->len == 0) {
        return TRUE;
    }
    while (s < e) {
        t = s[0];
        s[0] = e[0];
        e[0] = t;
        s++;
        e--;
    }
    return TRUE;
}

#pragma thumb reset
