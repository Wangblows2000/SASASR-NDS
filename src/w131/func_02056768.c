#include <nitro/types.h>

#pragma thumb on

char *func_02057074(const char *s, char c, u32 n);
s32 func_02057184(const char *a, const u8 *b, u32 n);

static inline char *Find_02056768(char *s, s32 c, u32 n) {
    return func_02057074(s, (s8)(u8)c, n);
}

char *func_02056768(char *hay, u32 hlen, const u8 *needle, u32 nlen) {
    char *p = hay;
    while (nlen <= hlen - (p - hay)) {
        p = Find_02056768(p, *needle, hlen - (p - hay));
        if (p == NULL) {
            break;
        }
        if (func_02057184(p, needle, nlen) == 0) {
            return p;
        }
        p++;
    }
    return NULL;
}

#pragma thumb reset
