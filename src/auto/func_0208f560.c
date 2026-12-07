/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210eb98[];
s32 func_020d683c();
s32 func_020e378c();

void func_0208f560(s32 p0, s32 p1, s32 p2, s32 p3) {
    func_020d683c(p2, 0x1000, data_0210eb98, p3, p0, p3, p1);
    func_020e378c(p2);
}

#pragma thumb reset
