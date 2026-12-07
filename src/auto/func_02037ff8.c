/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02114f5c[];

s32 func_02037ff8(void) {
    *(u32 *)((u8 *)data_02114f5c + 0x4) = (*(u32 *)((u8 *)data_02114f5c + 0x4) - 0x1);
    return (s32)data_02114f5c;
}

#pragma thumb reset
