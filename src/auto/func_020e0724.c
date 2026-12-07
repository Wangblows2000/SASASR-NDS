/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02113e00[];
s32 func_020e7c20();

void func_020e0724(void) {
    func_020e7c20(*(u32 *)data_02113e00);
}

#pragma thumb reset
