/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118478[];
s32 func_020403d8();
s32 func_0206c678();

void func_0204f834(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)data_02118478;
    if (t0 != 0) {
        s32 t1 = func_020403d8(t0);
        func_0206c678(((u8 *)p1 + 0x14), t1);
    }
}

#pragma thumb reset
