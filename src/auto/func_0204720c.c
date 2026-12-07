/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020434b0();
s32 func_02043520();

void func_0204720c(s32 p0) {
    s32 t0 = func_020434b0(p0, 5);
    func_02043520(p0, t0, 0x28);
}

#pragma thumb reset
