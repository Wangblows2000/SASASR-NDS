/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MATH_CountPopulation();

s32 WmGetSharedDataAddress(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = MATH_CountPopulation((((1 << p3) - 0x1) & (s32)p1));
    return ((s32)p2 + (*(u16 *)((u8 *)p0 + 0x810) * t0));
}

#pragma thumb reset
