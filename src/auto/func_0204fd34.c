/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118478[];
s32 func_0204a5ec();
s32 func_0206c650();

void func_0204fd34(s32 p0, u8 *p1) {
    s32 t0 = func_0204a5ec(*(u32 *)data_02118478, *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    func_0206c650(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset
