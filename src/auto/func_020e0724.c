/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02113e00[];
s32 _f2d();

void func_020e0724(void) {
    _f2d(*(u32 *)data_02113e00);
}

#pragma thumb reset
