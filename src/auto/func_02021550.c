/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02114cec[];
s32 func_0201865c();

void func_02021550(s32 p0) {
    *(u8 *)((u8 *)p0 + 0x212) = 1;
    func_0201865c(*(u32 *)data_02114cec, 1, 0x212);
}

#pragma thumb reset
