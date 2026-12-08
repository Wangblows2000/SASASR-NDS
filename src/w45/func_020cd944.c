#include <nitro/types.h>
#include "w45/hw.h"

#pragma thumb on

void func_020cd9cc(fx32 x);
void func_020cd9f0(fx32 x);
s64 func_020cd988(void);

fx32 func_020cd944(fx32 x) {
    if (x > 0) {
        s64 inv;
        u32 s;
        func_020cd9cc(x);
        func_020cd9f0(x);
        inv = func_020cd988();
        while (W45_SQRTCNT & W45_BUSY) {
        }
        s = W45_SQRT_RES;
        return (fx32)((s64)((u64)inv * s + 0x20000000000ULL) >> 42);
    }
    return 0;
}

#pragma thumb reset
