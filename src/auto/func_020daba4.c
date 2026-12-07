/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212b6f0[];
s32 func_020daac0();

void func_020daba4(s32 p0, s32 p1) {
    func_020daac0(data_0212b6f0, p0, p1, 0);
}

#pragma thumb reset
