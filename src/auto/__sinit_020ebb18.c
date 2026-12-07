/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02115174[];

void __sinit_020ebb18(void) {
    *(u32 *)data_02115174 = 0x1800;
    *(u32 *)((u8 *)data_02115174 + 0x4) = 0x1800;
    *(u32 *)((u8 *)data_02115174 + 0x8) = 0x2333;
    *(u32 *)((u8 *)data_02115174 + 0xc) = 0x1800;
    *(u32 *)((u8 *)data_02115174 + 0x10) = 0x2000;
    *(u32 *)((u8 *)data_02115174 + 0x14) = 0x1b33;
    *(u32 *)((u8 *)data_02115174 + 0x18) = 0x1800;
    *(u32 *)((u8 *)data_02115174 + 0x1c) = 0x1800;
    *(u32 *)((u8 *)data_02115174 + 0x20) = 0x1800;
    *(u32 *)((u8 *)data_02115174 + 0x24) = ((u32)0x2000 >> 1);
    *(u32 *)((u8 *)data_02115174 + 0x28) = ((u32)0x2000 >> 1);
    *(u32 *)((u8 *)data_02115174 + 0x2c) = ((u32)0x2000 >> 1);
    *(u32 *)((u8 *)data_02115174 + 0x30) = 0x1b33;
    *(u32 *)((u8 *)data_02115174 + 0x34) = 0x1800;
    *(u32 *)((u8 *)data_02115174 + 0x38) = 0x1800;
    *(u32 *)((u8 *)data_02115174 + 0x3c) = 0x1800;
    *(u32 *)((u8 *)data_02115174 + 0x40) = 0x1800;
    *(u32 *)((u8 *)data_02115174 + 0x44) = 0x1800;
    *(u32 *)((u8 *)data_02115174 + 0x48) = 0x1800;
    *(u32 *)((u8 *)data_02115174 + 0x4c) = ((u32)0x2000 >> 1);
}

#pragma thumb reset
