#include <nitro/types.h>
#include "w45/hw.h"

#pragma thumb on

fx32 func_020cda18(void);

fx32 func_020cd920(fx32 x) {
    if (x > 0) {
        W45_SQRTCNT = 1;
        *(volatile u64 *)0x040002b8 = (u64)x << 32;
        return func_020cda18();
    }
    return 0;
}

#pragma thumb reset
