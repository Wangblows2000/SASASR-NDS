#include <nitro/types.h>
#include "libs/MSL/math/e_log10.h"
#include "libs/DWC/auth/dwc_auth.h"
#include "libs/MSL/math/w_log.h"

#pragma thumb on

#define HIW(d) (*(1 + (s32 *)&(d)))
#define LOW(d) (*(u32 *)&(d))

double __ieee754_log10(double x) {
    double t;
    double r;
    s32 bit;
    s32 e;
    s32 hi = HIW(x);
    u32 lo = LOW(x);
    e = 0;
    if (hi < 0x00100000) {
        if (((hi & 0x7fffffff) | lo) == 0) {
            errno = 0x21;
            return -18014398509481984.0 / zero_e_log10;
        }
        if (hi < 0) {
            errno = 0x21;
            return (x - x) / zero_e_log10;
        }
        e -= 54;
        x *= 18014398509481984.0;
        hi = HIW(x);
    }
    if (hi >= 0x7ff00000) return x + x;
    e += (hi >> 20) - 1023;
    bit = (u32)(e & 0x80000000) >> 31;
    hi = (hi & 0x000fffff) | ((0x3ff - bit) << 20);
    t = (double)(e + bit);
    HIW(x) = hi;
    r = 3.6942390771589308e-13 * t + 0.43429448190325182 * ((double (*)(double))log)(x);
    return r + 0.30102999566361177 * t;
}

#pragma thumb reset
