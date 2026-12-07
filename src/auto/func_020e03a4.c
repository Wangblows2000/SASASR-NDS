/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212c288[];

void func_020e03a4(void) {
    *(u32 *)((u8 *)data_0212c288 + 0x4) = 0;
}

#pragma thumb reset
