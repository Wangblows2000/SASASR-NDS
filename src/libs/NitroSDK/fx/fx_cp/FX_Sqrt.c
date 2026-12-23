#include <nitro/types.h>
#include "w45/hw.h"

#pragma thumb on

fx32 FX_GetSqrtResult(void);

fx32 FX_Sqrt(fx32 x) {
    if (x > 0) {
        W45_SQRTCNT = 1;
        *(volatile u64 *)0x040002b8 = (u64)x << 32;
        return FX_GetSqrtResult();
    }
    return 0;
}

#pragma thumb reset
