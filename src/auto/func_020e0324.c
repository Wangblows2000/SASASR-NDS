/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212c284[];
s32 func_020d86f4();

void func_020e0324(s32 p0, s32 p1) {
    if ((0x3f & (s32)p1) == 1) {
        *(u16 *)data_0212c284 = 1;
        return;
    }
    func_020d86f4((0x3f & (s32)p1), p1);
}

#pragma thumb reset
