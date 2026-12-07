/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021260e0[];

void func_020c3000(void) {
    *(u32 *)((u8 *)data_021260e0 + 0x4) = 0;
}

#pragma thumb reset
