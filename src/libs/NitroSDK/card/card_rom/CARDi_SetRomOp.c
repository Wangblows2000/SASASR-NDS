#include <nitro/types.h>

#pragma thumb on

#define BSWAP32_020c9ef0(x) ((((x) & 0xff000000) >> 24) | (((x) & 0x00ff0000) >> 8) | (((x) & 0x0000ff00) << 8) | ((x) << 24))

void CARDi_SetRomOp(u32 hi, u32 lo) {
    u32 a = (lo >> 8) | (hi << 24);
    u32 b = lo << 24;
    while (*(vu32 *)0x040001a4 & 0x80000000) {
    }
    *(vu16 *)0x040001a0 = (u16)((*(vu16 *)0x040001a0 & ~0x2000) | 0xc000);
    *(vu32 *)0x040001a8 = BSWAP32_020c9ef0(a);
    *(vu32 *)0x040001ac = BSWAP32_020c9ef0(b);
}

#pragma thumb reset
