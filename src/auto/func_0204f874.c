/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118478[];
s32 func_0204a448();

void func_0204f874(void) {
    s32 t0 = *(u32 *)data_02118478;
    if (t0 != 0) {
        func_0204a448(t0);
    }
}

#pragma thumb reset
