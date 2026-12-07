/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118478[];
s32 func_0204ab0c();

void func_020502bc(void) {
    s32 t0 = *(u32 *)data_02118478;
    if (t0 != 0) {
        func_0204ab0c(t0);
    }
}

#pragma thumb reset
