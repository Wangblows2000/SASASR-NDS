/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208e3c8();
extern u8 data_0212036c[];

void func_020895e4(s32 p0) {
    func_0208e3c8(0, p0);
    *(u32 *)((u8 *)*(u32 *)((u8 *)data_0212036c + 0x4) + 0x14) = 0;
}

#pragma thumb reset
