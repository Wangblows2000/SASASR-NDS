/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209f5e0();
s32 func_0209f4e0();

void func_020a0f0c(void) {
    s32 t0 = func_0209f5e0();
    if (t0 != 0) {
        func_0209f4e0();
    }
}

#pragma thumb reset
