#include <nitro/types.h>
#include "engine/Audio/AudioMemoryFind.h"
#include "engine/Audio/AudioUtil.h"

#pragma thumb on

static inline char *Find_02056768(char *s, s32 c, u32 n) {
    return ((char * (*)(const char *, char, u32))AudioUtil_MemChr)(s, (s8)(u8)c, n);
}

char *AudioMemory_Find(char *hay, u32 hlen, const u8 *needle, u32 nlen) {
    char *p = hay;
    while (nlen <= hlen - (p - hay)) {
        p = Find_02056768(p, *needle, hlen - (p - hay));
        if (p == NULL) {
            break;
        }
        if (((s32 (*)(const char *, const u8 *, u32))AudioUtil_MemCmp)(p, needle, nlen) == 0) {
            return p;
        }
        p++;
    }
    return NULL;
}

#pragma thumb reset
