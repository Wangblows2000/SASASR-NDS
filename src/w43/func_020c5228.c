#include <nitro/types.h>

#pragma thumb on

typedef struct UnkBits_020c5228 {
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b4 : 1;
    u32 b8 : 29;
} UnkBits_020c5228;

u32 func_020c5228(UnkBits_020c5228 a, UnkBits_020c5228 b) {
    u32 aMid = a.b2 + a.b1;
    u32 aBig = a.b8;
    u32 aQ = a.b4;
    u32 bMid = b.b2 + b.b1;
    u32 bQ = b.b4;
    u32 bBig = b.b8;
    u32 n = 0;
    n += aBig * bBig;
    n += (aQ + aMid * 2) * bBig;
    n += (bQ + bMid * 2) * aBig;
    n += (aMid + aQ) * (bMid + bQ);
    return n;
}

#pragma thumb reset
