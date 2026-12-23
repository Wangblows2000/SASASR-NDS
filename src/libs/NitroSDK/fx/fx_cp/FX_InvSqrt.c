#include <nitro/types.h>
#include "w45/hw.h"

#pragma thumb on

void FX_InvAsync(fx32 x);
void FX_SqrtAsync(fx32 x);
s64 FX_GetDivResultFx64c(void);

fx32 FX_InvSqrt(fx32 x) {
    if (x > 0) {
        s64 inv;
        u32 s;
        FX_InvAsync(x);
        FX_SqrtAsync(x);
        inv = FX_GetDivResultFx64c();
        while (W45_SQRTCNT & W45_BUSY) {
        }
        s = W45_SQRT_RES;
        return (fx32)((s64)((u64)inv * s + 0x20000000000ULL) >> 42);
    }
    return 0;
}

#pragma thumb reset
