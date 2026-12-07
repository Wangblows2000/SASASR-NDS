/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129620[];

void func_020d439c(s32 p0) {
    *(u16 *)((u8 *)data_02129620 + 0x8) = p0;
}

#pragma thumb reset
