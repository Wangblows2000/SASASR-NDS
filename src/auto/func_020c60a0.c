/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02126368[];

void func_020c60a0(s32 p0) {
    *(u32 *)((u8 *)data_02126368 + 0x8) = p0;
}

#pragma thumb reset
