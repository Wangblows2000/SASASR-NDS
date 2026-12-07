/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02107b24[];

void __sinit_020ebac4(void) {
    *(u32 *)((u8 *)data_02107b24 + 0x10) = 0;
    *(u32 *)((u8 *)data_02107b24 + 0x14) = 0;
    *(u32 *)((u8 *)data_02107b24 + 0x18) = 0;
    *(u32 *)((u8 *)data_02107b24 + 0x1c) = 0x1000;
    *(u32 *)((u8 *)data_02107b24 + 0x20) = 0;
    *(u32 *)((u8 *)data_02107b24 + 0x24) = 0;
    *(u32 *)((u8 *)data_02107b24 + 0x28) = 0;
    *(u32 *)((u8 *)data_02107b24 + 0x2c) = 0;
}

#pragma thumb reset
