/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129668[];
s32 func_020d5174();

void func_020d485c(s32 p0) {
    *(u32 *)((u8 *)data_02129668 + 0x4) = p0;
    func_020d5174(p0, 0, 0x21c);
}

#pragma thumb reset
