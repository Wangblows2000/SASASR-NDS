#include <nitro/types.h>
#include "libs/MSL/math/s_frexp.h"

#pragma thumb on
double frexp(double x, int *eptr) {
    s32 hx = ((s32 *)&x)[1];
    s32 ix = hx & 0x7fffffff;
    s32 lx = ((s32 *)&x)[0];
    *eptr = 0;
    if (ix >= 0x7ff00000 || (ix | lx) == 0) {
        return x;
    }
    if (ix < 0x00100000) {
        x *= 18014398509481984.0;
        hx = ((s32 *)&x)[1];
        ix = hx & 0x7fffffff;
        *eptr = -54;
    }
    *eptr += (ix >> 20) - 1022;
    hx = (hx & 0x800fffff) | 0x3fe00000;
    ((s32 *)&x)[1] = hx;
    return x;
}
#pragma thumb reset
