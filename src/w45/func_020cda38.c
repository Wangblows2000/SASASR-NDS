#include <nitro/types.h>
#include "w45/hw.h"

#pragma thumb on

void func_020cda38(fx32 numer, fx32 denom) {
    W45_DIVCNT = 1;
    *(volatile u64 *)0x04000290 = ((u64)numer << 32);
    *(volatile u64 *)0x04000298 = (s64)(u32)denom;
}

#pragma thumb reset
