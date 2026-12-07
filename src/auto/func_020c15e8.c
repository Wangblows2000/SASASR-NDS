/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c15b0();

void func_020c15e8(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x1c) = p1;
    func_020c15b0(p0, p1);
}

#pragma thumb reset
