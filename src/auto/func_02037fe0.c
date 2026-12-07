/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02114f5c[];
extern u8 data_02114f78[];

void func_02037fe0(s32 p0) {
    s32 t0 = (*(u32 *)((u8 *)data_02114f5c + 0x4) + 0x1);
    *(u32 *)((u8 *)data_02114f5c + 0x4) = t0;
    *(u32 *)((u8 *)data_02114f78 + (t0 << 2)) = p0;
}

#pragma thumb reset
