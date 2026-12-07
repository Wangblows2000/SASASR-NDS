/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118478[];
s32 func_020403b4();
s32 func_0206c650();

void func_0204f7b4(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)data_02118478;
    if (t0 != 0) {
        s32 t1 = func_020403b4(t0);
        func_0206c650(((u8 *)p1 + 0x14), t1);
    }
}

#pragma thumb reset
