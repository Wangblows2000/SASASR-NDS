/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206f1cc();
s32 func_0206f250();

void func_0206f268(s32 p0) {
    s32 t0 = func_0206f1cc(1);
    *(u32 *)((u8 *)t0 + 0xc) = p0;
    s32 t1 = func_0206f250();
    *(u8 *)((u8 *)t0 + 0xa) = t1;
}

#pragma thumb reset
