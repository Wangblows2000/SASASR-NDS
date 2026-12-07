/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020372dc();
s32 func_0206c650();

void func_02054e78(s32 p0, s32 p1) {
    s32 t0 = func_020372dc();
    func_0206c650(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset
