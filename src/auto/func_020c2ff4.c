/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021260e0[];

void func_020c2ff4(s32 p0) {
    *(u32 *)((u8 *)data_021260e0 + 0x8) = p0;
}

#pragma thumb reset
