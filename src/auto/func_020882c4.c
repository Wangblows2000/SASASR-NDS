/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212035c[];

void func_020882c4(void) {
    *(u8 *)((u8 *)*(u32 *)data_0212035c + 0x1e) = 0;
}

#pragma thumb reset
