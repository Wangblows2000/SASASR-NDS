/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129a64[];
s32 func_020d64c0();

void func_020d8158(void) {
    if (*(u16 *)data_02129a64 == 0) {
        *(u16 *)data_02129a64 = 1;
        *(u32 *)((u8 *)data_02129a64 + 0xc) = 0;
        *(u32 *)((u8 *)data_02129a64 + 0x10) = 0;
        func_020d64c0(4);
        *(u32 *)((u8 *)data_02129a64 + 0x8) = 0;
        *(u32 *)((u8 *)data_02129a64 + 0x4) = 0;
    }
}

#pragma thumb reset
