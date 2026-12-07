/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02117630[];
s32 func_02040a98();

void func_020408cc(s32 p0, s32 p1, s32 p2) {
    func_02040a98(*(u32 *)data_02117630, p0, p1, p2);
}

#pragma thumb reset
