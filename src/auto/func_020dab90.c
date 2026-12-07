/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212b6f8[];
s32 func_020daac0();

void func_020dab90(s32 p0) {
    func_020daac0(data_0212b6f8, p0, 0xff, 0);
}

#pragma thumb reset
