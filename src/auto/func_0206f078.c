/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206f1cc();
s32 func_020d5088();

void func_0206f078(s32 p0, s32 p1) {
    s32 t0 = func_0206f1cc(0x10);
    func_020d5088(p1, (t0 + ((s32)p0 << 8)), 0xf0);
}

#pragma thumb reset
