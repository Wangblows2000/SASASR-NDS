/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020434d8();
s32 func_02043520();

void func_0204561c(s32 p0, s32 p1) {
    s32 t0 = func_020434d8(p0, 3, 4);
    *(u32 *)((u8 *)t0 + 0x4) = p1;
    func_02043520(p0, t0, -1);
}

#pragma thumb reset
