#include <nitro/types.h>
#include "libs/NitroSystem/g2d/g2di_BitReader.h"

#pragma thumb on

u32 NNSi_G2dBitReaderRead(NNSiG2dBitReader *r, int n) {
    int bits = r->numRestBits;
    u32 v = r->current;
    if (bits < n) {
        int rest = n - bits;
        v <<= rest;
        r->current = *r->pSrc++;
        r->numRestBits = 8;
        v |= NNSi_G2dBitReaderRead(r, rest);
    } else {
        r->numRestBits = bits - n;
        v >>= bits - n;
    }
    return v & (0xff >> (8 - n));
}

#pragma thumb reset
