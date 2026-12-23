#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 len;
    u32 d[64];
} UnkBn_0209d7d8;

BOOL gsiLargeIntInverseMod(UnkBn_0209d7d8 *m, u32 *out) {
    u32 i;
    u32 n0;
    u64 pow;
    u64 y;
    u64 t;
    n0 = m->d[0];
    pow = 2;
    y = 1;
    for (i = 2; i <= 32; i++) {
        t = (u64)n0 * y;
        if ((t & ((pow << 1) - 1)) > pow) {
            y += pow;
        }
        pow <<= 1;
    }
    *out = pow - y;
    return TRUE;
}

#pragma thumb reset
