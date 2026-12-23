#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 len;
    u32 d[64];
} UnkBn_0209ca7c;

BOOL gsiLargeIntStripLeadingZeroes(UnkBn_0209ca7c *a) {
    while (a->len != 0 && ((u32 *)a)[a->len] == 0) {
        a->len--;
    }
    return TRUE;
}

#pragma thumb reset
