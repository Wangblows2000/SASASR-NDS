/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 CARDi_SetRomOp();

void CARDi_SetRomOpReadPage1(s32 p0) {
    CARDi_SetRomOp(0xb7, p0);
    *(volatile u32 *)0x40001a4 = ((*(u32 *)0x2fffae0 & 0xf8ffffff) | 0xa1000000);
}

#pragma thumb reset
