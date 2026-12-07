/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212043c[];

void func_02090088(void) {
    ((s32 (*)())*(u32 *)((u8 *)*(u32 *)((u8 *)data_0212043c + 0xc) + 0x2c))(0, *(u8 *)((u8 *)*(u32 *)((u8 *)data_0212043c + 0xc) + 0x1d), *(u32 *)((u8 *)*(u32 *)((u8 *)data_0212043c + 0xc) + 0x30));
    *(u32 *)*(u32 *)((u8 *)data_0212043c + 0xc) = 2;
}

#pragma thumb reset
