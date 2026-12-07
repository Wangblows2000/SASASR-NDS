/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c15b0();
s32 func_020c1e20();

void func_020c1f20(u8 *p0) {
    func_020c15b0();
    *(u32 *)((u8 *)p0 + 0xc) = 1;
    func_020c1e20(p0);
}

#pragma thumb reset
