/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d01cc();

void func_020ce828(s32 p0) {
    *(volatile u32 *)0x4000400 = 0x34;
    func_020d01cc(p0, 0x4000400, 0x34);
}

#pragma thumb reset
