/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02114994[];

void func_02016cdc(s32 p0) {
    *(u32 *)((u8 *)data_02114994 + 0x10) = p0;
    *(u8 *)((u8 *)data_02114994 + 0x2) = 1;
}

#pragma thumb reset
