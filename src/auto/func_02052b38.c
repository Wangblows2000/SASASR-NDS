/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02012fcc();
s32 func_0206c650();

void func_02052b38(s32 p0, s32 p1) {
    s32 t0 = func_02012fcc();
    func_0206c650(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset
