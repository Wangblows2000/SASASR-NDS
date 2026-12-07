/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020434d8();
s32 func_020d5208();
s32 func_02043520();

void func_02043a68(s32 p0, s32 p1) {
    s32 t0 = func_020434d8(p0, 6, 8);
    func_020d5208(p1, (t0 + 0x4), 8);
    func_02043520(p0, t0, -1);
}

#pragma thumb reset
