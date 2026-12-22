#include <nitro/types.h>

#pragma thumb on

#define HIW(d) (*(1 + (s32 *)&(d)))
#define LOW(d) (*(u32 *)&(d))

#define LN2_HI 0.6931471803691238
#define LN2_LO 1.9082149292705877e-10

extern int data_0212ce24;     /* errno */
extern double data_0212ce48;  /* 0.0 */

/* Natural logarithm: x = 2^e * (1 + f), series in s = f / (2 + f). */
double func_020e56dc(double x) {
    double half;
    double top;
    double corr;
    double f;
    double s;
    double z;
    double rem;
    double w;
    double odd;
    double even;
    double de;
    s32 e;
    s32 hi;
    s32 sel;
    s32 sel2;
    u32 lo;

    hi = HIW(x);
    lo = LOW(x);
    e = 0;
    if (hi < 0x00100000) {
        if (((hi & 0x7fffffff) | lo) == 0) {
            return -18014398509481984.0 / data_0212ce48;
        }
        if (hi < 0) {
            data_0212ce24 = 0x21;
            return (x - x) / data_0212ce48;
        }
        e -= 54;
        x *= 18014398509481984.0;
        hi = HIW(x);
    }
    if (hi >= 0x7ff00000) return x + x;
    e += (hi >> 20) - 1023;
    hi &= 0x000fffff;
    sel = (hi + 0x95f64) & 0x100000;
    HIW(x) = hi | (sel ^ 0x3ff00000);
    e += sel >> 20;
    f = x - 1.0;
    if ((0x000fffff & (2 + hi)) < 3) {
        if (f == data_0212ce48) {
            if (e == 0) return data_0212ce48;
            de = (double)e;
            return de * LN2_HI + de * LN2_LO;
        }
        rem = f * f * (0.5 - 0.3333333333333333 * f);
        if (e == 0) return f - rem;
        de = (double)e;
        return de * LN2_HI - ((rem - de * LN2_LO) - f);
    }
    s = f / (2.0 + f);
    de = (double)e;
    z = s * s;
    sel = hi - 0x6147a;
    w = z * z;
    sel2 = 0x6b851 - hi;
    even = w * (0.3999999999940942 + w * (0.22222198432149784 + w * 0.15313837699209373));
    odd = z * (0.6666666666666735 + w * (0.2857142874366239 + w * (0.1818357216161805 + w * 0.14798198605116586)));
    sel |= sel2;
    rem = odd + even;
    if (sel > 0) {
        half = 0.5 * f * f;
        if (e == 0) return f - (half - s * (half + rem));
        top = de * LN2_HI;
        corr = s * (half + rem);
        return top - ((half - (corr + de * LN2_LO)) - f);
    }
    if (e == 0) return f - s * (f - rem);
    return de * LN2_HI - ((s * (f - rem) - de * LN2_LO) - f);
}

#pragma thumb reset
