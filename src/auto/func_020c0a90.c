/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212413c[];

void func_020c0a90(void) {
    *(u32 *)data_0212413c = 0;
    *(u32 *)((u8 *)data_0212413c + 0x4) = *(u32 *)((u8 *)data_0212413c + 0x8);
}

#pragma thumb reset
