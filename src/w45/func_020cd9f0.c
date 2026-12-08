#include <nitro/types.h>
#include "w45/hw.h"

#pragma thumb on

void func_020cd9f0(fx32 x) {
    if (x > 0) {
        W45_SQRTCNT = 1;
        *(volatile u64 *)0x040002b8 = (u64)x << 32;
    } else {
        W45_SQRTCNT = 1;
        *(volatile u64 *)0x040002b8 = 0;
    }
}

#pragma thumb reset
