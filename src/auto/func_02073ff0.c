/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211dd0c[];
s32 func_020d5208();

void func_02073ff0(s32 p0) {
    func_020d5208(p0, data_0211dd0c, 0xe);
}

#pragma thumb reset
