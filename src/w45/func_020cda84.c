#include <nitro/types.h>
#include "w45/hw.h"

#pragma thumb on

s32 func_020cda84(s32 numer, s32 denom) {
    W45_DIVCNT = 0;
    *(volatile u32 *)0x04000290 = numer;
    *(volatile u64 *)0x04000298 = (u32)denom;
    while (W45_DIVCNT & W45_BUSY) {
    }
    return *(s32 *)0x040002a8;
}

#pragma thumb reset
