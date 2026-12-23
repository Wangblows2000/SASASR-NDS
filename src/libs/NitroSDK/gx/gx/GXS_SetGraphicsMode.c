/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void GXS_SetGraphicsMode(s32 p0) {
    *(volatile u32 *)0x4001000 = ((s32)p0 | (*(volatile u32 *)0x4001000 & ~7));
}

#pragma thumb reset
