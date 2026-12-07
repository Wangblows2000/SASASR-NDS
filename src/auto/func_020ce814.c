/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d018c();

void func_020ce814(s32 p0) {
    *(volatile u32 *)0x4000400 = 0x17;
    func_020d018c(p0, 0x4000400, 0x17);
}

#pragma thumb reset
