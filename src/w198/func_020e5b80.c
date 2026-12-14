#include <nitro/types.h>

#pragma thumb on

#define HIW(d) (*(1 + (s32 *)&(d)))
#define LOW(d) (*(u32 *)&(d))

extern int data_0212ce24;     /* errno */
extern double data_0212ce50;  /* 0.0 */

double func_020e6aa8(double x); /* natural log */

double func_020e5b80(double x) {
    double t;
    double r;
    s32 bit;
    s32 e;
    s32 hi = HIW(x);
    u32 lo = LOW(x);
    e = 0;
    if (hi < 0x00100000) {
        if (((hi & 0x7fffffff) | lo) == 0) {
            data_0212ce24 = 0x21;
            return -18014398509481984.0 / data_0212ce50;
        }
        if (hi < 0) {
            data_0212ce24 = 0x21;
            return (x - x) / data_0212ce50;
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
    r = 3.6942390771589308e-13 * t + 0.43429448190325182 * func_020e6aa8(x);
    return r + 0.30102999566361177 * t;
}

#pragma thumb reset
