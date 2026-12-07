/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212954c[];
extern u8 data_0212956c[];

void func_020d2df8(void) {
    *(u16 *)((u8 *)*(u32 *)((u8 *)data_0212954c + 0x1c) + 0x4b0) = 1;
    *(u8 *)((u8 *)data_0212956c + 0x6) = *(u8 *)((u8 *)*(u32 *)((u8 *)data_0212954c + 0x1c) + 0x4b4);
    *(u8 *)((u8 *)data_0212956c + 0x4) = 5;
}

#pragma thumb reset
