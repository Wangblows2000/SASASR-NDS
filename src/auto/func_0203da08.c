/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02115250[];
s32 func_0203d6f0();
extern u8 data_0211535c[];

void func_0203da08(s32 p0, s32 p1) {
    if (((s32)p0 & 1) != 0) {
        func_0203d6f0(data_02115250, p1, 1);
        return;
    }
    func_0203d6f0(data_0211535c);
}

#pragma thumb reset
