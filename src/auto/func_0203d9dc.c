/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02115250[];
s32 func_0203d6b8();
extern u8 data_0211535c[];

void func_0203d9dc(s32 p0, s32 p1) {
    if ((1 & (s32)p0) != 0) {
        func_0203d6b8(data_02115250);
    }
    if ((2 & (s32)p0) != 0) {
        func_0203d6b8(data_0211535c, p1);
    }
}

#pragma thumb reset
