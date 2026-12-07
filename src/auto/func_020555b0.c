/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020e378c();
s32 func_0206c650();

void func_020555b0(s32 p0, u8 *p1) {
    s32 t0 = func_020e378c(*(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    func_0206c650(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset
