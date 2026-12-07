/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212956c[];

void func_020d2be4(void) {
    *(u8 *)((u8 *)data_0212956c + 0x5) = 0;
    *(u8 *)((u8 *)data_0212956c + 0x6) = 0;
    *(u8 *)((u8 *)data_0212956c + 0x7) = 0;
    *(u8 *)((u8 *)data_0212956c + 0x8) = 0;
    *(u8 *)((u8 *)data_0212956c + 0x9) = 0;
}

#pragma thumb reset
