/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02113774[];

void func_020bca80(s32 p0) {
    *(u32 *)((u8 *)data_02113774 + 0x4) = p0;
}

#pragma thumb reset
