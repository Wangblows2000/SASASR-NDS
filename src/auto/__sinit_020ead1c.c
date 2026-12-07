/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210495c[];

void __sinit_020ead1c(void) {
    *(u32 *)data_0210495c = 0x1400;
    *(u32 *)((u8 *)data_0210495c + 0x4) = 0x666;
    *(u32 *)((u8 *)data_0210495c + 0x8) = 0xccd;
    *(u32 *)((u8 *)data_0210495c + 0xc) = 0x4cd;
    *(u32 *)((u8 *)data_0210495c + 0x10) = 0x2000;
    *(u32 *)((u8 *)data_0210495c + 0x20) = 0x1400;
    *(u32 *)((u8 *)data_0210495c + 0x24) = 0x666;
    *(u32 *)((u8 *)data_0210495c + 0x28) = 0xccd;
    *(u32 *)((u8 *)data_0210495c + 0x2c) = ((u32)0x2000 >> 3);
    *(u32 *)((u8 *)data_0210495c + 0x30) = 0x2000;
    *(u32 *)((u8 *)data_0210495c + 0x40) = 0x1400;
    *(u32 *)((u8 *)data_0210495c + 0x44) = 0x666;
    *(u32 *)((u8 *)data_0210495c + 0x48) = 0xccd;
    *(u32 *)((u8 *)data_0210495c + 0x4c) = ((u32)0xccd >> 2);
    *(u32 *)((u8 *)data_0210495c + 0x50) = 0x2000;
}

#pragma thumb reset
