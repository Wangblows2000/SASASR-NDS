/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129b20[];

void func_020d8e90(s32 p0) {
    *(u32 *)((u8 *)data_02129b20 + 0x24) = p0;
}

#pragma thumb reset
