/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118478[];
s32 func_0204a638();
s32 func_0206c650();

void func_0204fd70(s32 p0, s32 p1) {
    s32 t0 = func_0204a638(*(u32 *)data_02118478);
    func_0206c650(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset
