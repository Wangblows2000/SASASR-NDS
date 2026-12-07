/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206f1cc();
s32 func_0206f318();

void func_0206f2ec(s32 p0) {
    s32 t0 = func_0206f1cc(1);
    s32 t1 = func_0206f1cc(0x10);
    s32 t2 = func_0206f318(p0);
    *(u8 *)(t0 + 0x23) = ((u32)(*(u8 *)((t1 + (t2 << 8)) + 0xe6) << 0x1e) >> 0x1e);
}

#pragma thumb reset
