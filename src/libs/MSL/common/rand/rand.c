/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sNext_rand[];

s32 rand(void) {
    s32 t0 = ((0x41c64e6d * *(u32 *)sNext_rand) + 0x3039);
    *(u32 *)sNext_rand = t0;
    return (0x7fff & ((u32)t0 >> 0x10));
}

#pragma thumb reset
