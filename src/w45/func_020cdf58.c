#include <nitro/types.h>

#pragma thumb on

s64 func_020cde44(s64 x);
s64 func_020cdd78(s64 x);

s64 func_020cdf58(fx32 x) {
    s64 q;
    s32 n;
    s64 r;
    if (x < 0) {
        return func_020cdf58(-x);
    }
    q = (s64)((u64)(s64)x * 0x145F306DDULL) >> 12;
    n = (s32)(q >> 32);
    q &= 0xFFFFFFFFLL;
    if (n & 1) {
        q = 0x100000000LL - q;
    }
    if ((n + 1) & 2) {
        r = func_020cdd78(q);
    } else {
        r = func_020cde44(q);
    }
    if (((n + 2) & 7) > 3) {
        r = -r;
    }
    return r;
}

#pragma thumb reset
