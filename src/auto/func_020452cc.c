/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02117838[];

void func_020452cc(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)data_02117838 + 0x4);
    *(u32 *)((u8 *)(*(u32 *)((u8 *)data_02117838 + 0x4) + ((s32)p1 << 2)) + 0x3348) = p0;
    *(u32 *)((u8 *)t0 + 0x333c) = 0;
}

#pragma thumb reset
