/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void G3X_SetDisp1DotDepth(s32 p0) {
    *(volatile u16 *)0x4000610 = (((s32)(s32)p0 >> 9) & 0x7fff);
}

#pragma thumb reset
