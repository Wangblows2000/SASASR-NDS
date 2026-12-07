/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02107b54[];

void __sinit_020ebae4(void) {
    *(u32 *)((u8 *)data_02107b54 + 0x30) = 0;
    *(u32 *)((u8 *)data_02107b54 + 0x34) = 0;
    *(u32 *)((u8 *)data_02107b54 + 0x38) = 0;
    *(u32 *)((u8 *)data_02107b54 + 0x24) = 0x1000;
    *(u32 *)((u8 *)data_02107b54 + 0x28) = 0;
    *(u32 *)((u8 *)data_02107b54 + 0x2c) = 0;
    *(u32 *)((u8 *)data_02107b54 + 0x18) = 0;
    *(u32 *)((u8 *)data_02107b54 + 0x1c) = 0x1000;
    *(u32 *)((u8 *)data_02107b54 + 0x20) = 0;
    *(u32 *)((u8 *)data_02107b54 + 0xc) = 0;
    *(u32 *)((u8 *)data_02107b54 + 0x10) = 0;
    *(u32 *)((u8 *)data_02107b54 + 0x14) = 0x1000;
    *(u32 *)data_02107b54 = 0x1000;
    *(u32 *)((u8 *)data_02107b54 + 0x4) = 0x1000;
    *(u32 *)((u8 *)data_02107b54 + 0x8) = 0x1000;
    *(u32 *)((u8 *)data_02107b54 + 0x3c) = ((u32)0x1000 >> 1);
    *(u32 *)((u8 *)data_02107b54 + 0x40) = ((u32)0x1000 >> 1);
    *(u32 *)((u8 *)data_02107b54 + 0x44) = ((u32)0x1000 >> 1);
}

#pragma thumb reset
