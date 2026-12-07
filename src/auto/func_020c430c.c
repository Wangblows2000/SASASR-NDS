/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02126100[];

void func_020c430c(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)data_02126100;
    *(u32 *)((u8 *)t0 + 0x2c) = p0;
    *(u32 *)((u8 *)t0 + 0x28) = p1;
}

#pragma thumb reset
