#include <nitro/types.h>
#pragma thumb on
u32 NNSi_G2dCalcRequiredOBJ(u32 a, u32 b) {
    u32 ah = a >> 3;
    u32 bh = b >> 3;
    u32 a4 = (a & 4) >> 2;
    u32 b4 = (b & 4) >> 2;
    u32 ax = ((a & 2) >> 1) + (a & 1);
    u32 bx = ((b & 2) >> 1) + (b & 1);
    u32 n = 0;
    n += ah * bh;
    n += bh * (a4 + ax * 2);
    n += ah * (b4 + bx * 2);
    n += (ax + a4) * (bx + b4);
    return n;
}
#pragma thumb reset
