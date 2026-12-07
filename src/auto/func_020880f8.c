/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120350[];

void func_020880f8(void) {
    *(u8 *)((u8 *)*(u32 *)data_02120350 + 0x604) = 1;
}

#pragma thumb reset
