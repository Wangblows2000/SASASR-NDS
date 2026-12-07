/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02114fc8[];
s32 func_020d7840();

void func_020383bc(s32 p0) {
    func_020d7840(0, *(u32 *)data_02114fc8, p0);
}

#pragma thumb reset
