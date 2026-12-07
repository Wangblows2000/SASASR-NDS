/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120368[];
s32 func_020c67b0();

void func_02089280(s32 p0, s32 p1) {
    func_020c67b0((*(u32 *)data_02120368 + 0xa0), p0, p1);
}

#pragma thumb reset
