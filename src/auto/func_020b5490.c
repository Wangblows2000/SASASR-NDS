/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02121b7c[];

s32 func_020b5490(void) {
    return *(u32 *)((u8 *)data_02121b7c + 0x4);
}

#pragma thumb reset
