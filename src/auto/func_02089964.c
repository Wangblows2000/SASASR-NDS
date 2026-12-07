/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212036c[];
s32 func_020d752c();
s32 func_020cf110();
s32 func_0208c580();
s32 func_0208e3c8();

void func_02089964(s32 p0) {
    func_020d752c(*(u32 *)data_0212036c, 0x600);
    func_020cf110(*(u32 *)data_0212036c, 0, 0x600);
    func_0208c580(*(u32 *)data_0212036c);
    func_0208e3c8(1, p0);
}

#pragma thumb reset
