#include <nitro/types.h>

#pragma thumb on

u8 func_020b1f48(const u8 *perm, u32 limit, const u8 *key, u32 keylen, u8 *rsum, u32 *keypos) {
    u32 mask;
    u32 u;
    u32 retry;
    if (limit == 0) {
        return 0;
    }
    retry = 0;
    mask = 1;
    while (mask < limit) {
        mask = (mask << 1) + 1;
    }
    do {
        *rsum = perm[*rsum] + key[(*keypos)++];
        if (*keypos >= keylen) {
            *keypos = 0;
            *rsum += keylen;
        }
        u = mask & *rsum;
        if (++retry > 11) {
            u %= limit;
        }
    } while (u > limit);
    return u;
}

#pragma thumb reset
