#include <nitro/types.h>
#include "libs/MSL/math/s_ldexp.h"
#include "libs/MSL/common/math_api.h"
#include "libs/MSL/math/s_copysign.h"

#pragma thumb on

double ldexp(double x, int n) {
    s32 k;
    s32 hx;
    s32 lx;

    if (__fpclassifyd(x) <= 2 || x == 0.0) {
        return x;
    }
    hx = ((s32 *)&x)[1];
    lx = ((s32 *)&x)[0];
    k = (hx & 0x7ff00000) >> 20;
    if (k == 0) {
        if ((lx | (hx & 0x7fffffff)) == 0) {
            return x;
        }
        x *= 18014398509481984.0;
        hx = ((s32 *)&x)[1];
        k = ((hx & 0x7ff00000) >> 20) - 54;
        if (n < -50000) {
            return 1.0e-300 * x;
        }
    }
    if (k == 0x7ff) {
        return x + x;
    }
    k = k + n;
    if (k > 0x7fe) {
        return 1.0e+300 * copysign(1.0e+300, x);
    }
    if (k > 0) {
        ((s32 *)&x)[1] = (hx & 0x800fffff) | (k << 20);
        return x;
    }
    if (k <= -54) {
        if (n > 50000) {
            return 1.0e+300 * copysign(1.0e+300, x);
        } else {
            return 1.0e-300 * copysign(1.0e-300, x);
        }
    }
    k += 54;
    ((s32 *)&x)[1] = (hx & 0x800fffff) | (k << 20);
    return x * 5.55111512312578270212e-17;
}

#pragma thumb reset
