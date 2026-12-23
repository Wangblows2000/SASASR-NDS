#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 *ptr;
    s8 bits;
    u8 cur;
} UnkBits_020c58cc;

u32 NNSi_G2dBitReaderRead(UnkBits_020c58cc *r, int n) {
    int bits = r->bits;
    u32 v = r->cur;
    if (bits < n) {
        int rest = n - bits;
        v <<= rest;
        r->cur = *r->ptr++;
        r->bits = 8;
        v |= NNSi_G2dBitReaderRead(r, rest);
    } else {
        r->bits = bits - n;
        v >>= bits - n;
    }
    return v & (0xff >> (8 - n));
}

#pragma thumb reset
