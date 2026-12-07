/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02115478[];
s32 func_020c1788();

void func_0203eac0(s32 p0, s32 p1) {
    func_020c1788(data_02115478, p0, p1);
}

#pragma thumb reset
