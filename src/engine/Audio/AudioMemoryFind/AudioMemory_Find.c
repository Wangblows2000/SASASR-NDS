#include <nitro/types.h>

#pragma thumb on

char *AudioUtil_MemChr(const char *s, char c, u32 n);
s32 AudioUtil_MemCmp(const char *a, const u8 *b, u32 n);

static inline char *Find_02056768(char *s, s32 c, u32 n) {
    return AudioUtil_MemChr(s, (s8)(u8)c, n);
}

char *AudioMemory_Find(char *hay, u32 hlen, const u8 *needle, u32 nlen) {
    char *p = hay;
    while (nlen <= hlen - (p - hay)) {
        p = Find_02056768(p, *needle, hlen - (p - hay));
        if (p == NULL) {
            break;
        }
        if (AudioUtil_MemCmp(p, needle, nlen) == 0) {
            return p;
        }
        p++;
    }
    return NULL;
}

#pragma thumb reset
