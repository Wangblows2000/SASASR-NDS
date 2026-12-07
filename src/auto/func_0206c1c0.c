/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206c5d4();
s32 func_02069ba4();

void func_0206c1c0(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x4) == 5) {
        func_0206c5d4((*(u32 *)p0 - 0x2));
        return;
    }
    s32 t0 = func_02069ba4();
    if (t0 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x14))(t0, *(u32 *)p0);
    }
}

#pragma thumb reset
