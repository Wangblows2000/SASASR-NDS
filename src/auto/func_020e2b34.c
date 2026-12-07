/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02114060[];

s32 func_020e2b34(void) {
    s32 t0 = ((0x41c64e6d * *(u32 *)data_02114060) + 0x3039);
    *(u32 *)data_02114060 = t0;
    return (0x7fff & ((u32)t0 >> 0x10));
}

#pragma thumb reset
