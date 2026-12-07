/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118478[];
s32 func_0206c68c();

void func_0204fe8c(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)data_02118478;
    if (t0 != 0) {
        func_0206c68c(((u8 *)p1 + 0x14), *(u32 *)t0, t0);
    }
}

#pragma thumb reset
