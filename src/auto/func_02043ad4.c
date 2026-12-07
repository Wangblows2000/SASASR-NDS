/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020434b0();
s32 func_02043520();

void func_02043ad4(s32 p0) {
    s32 t0 = func_020434b0(p0, 0xa);
    func_02043520(p0, t0, 5);
}

#pragma thumb reset
