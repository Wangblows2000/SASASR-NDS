/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129a58[];
s32 func_020d7d30();
s32 func_020d64c0();

void func_020d7ec0(void) {
    if (*(u16 *)data_02129a58 == 0) {
        *(u16 *)data_02129a58 = 1;
        func_020d7d30(1);
        *(u32 *)((u8 *)data_02129a58 + 0x4) = 0;
        *(u32 *)((u8 *)data_02129a58 + 0x8) = 0;
        func_020d64c0(0x10);
    }
}

#pragma thumb reset
