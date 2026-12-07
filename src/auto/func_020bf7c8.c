/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211395d[];
s32 func_020bf700();
s32 func_020bf148();

void func_020bf7c8(s32 p0, s32 p1) {
    func_020bf700(p0, data_0211395d, 0x2c);
    func_020bf148(p1, p0, 0x14);
}

#pragma thumb reset
