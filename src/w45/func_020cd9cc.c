#include <nitro/types.h>
#include "w45/hw.h"

#pragma thumb on

void func_020cd9cc(fx32 x) {
    W45_DIVCNT = 1;
    *(volatile u64 *)0x04000290 = (u64)1 << 44;
    *(volatile u64 *)0x04000298 = (u32)x;
}

#pragma thumb reset
