/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d01b0();

void func_020ce800(s32 p0) {
    *(volatile u32 *)0x4000400 = 0x16;
    func_020d01b0(p0, 0x4000400, 0x16);
}

#pragma thumb reset
