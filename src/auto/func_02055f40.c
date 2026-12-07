/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118c0c[];
s32 func_02064d70();
s32 func_0206c9c0();
s32 func_0206c6e0();

void func_02055f40(s32 p0, u8 *p1) {
    s32 t0 = func_02064d70(data_02118c0c, *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    if (t0 != 0) {
        s32 t1 = func_0206c9c0();
        func_0206c6e0(((u8 *)p1 + 0x14), t1);
    }
}

#pragma thumb reset
