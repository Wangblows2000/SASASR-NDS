/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208d8f8();
s32 func_0207c3bc();
s32 func_020859c4();

void func_02085adc(void) {
    s32 t0 = func_0208d8f8(2);
    if (t0 != 0) {
        func_0207c3bc(0);
        return;
    }
    s32 t1 = func_020859c4();
    if (t1 != 0) {
        func_0207c3bc(0);
    }
}

#pragma thumb reset
