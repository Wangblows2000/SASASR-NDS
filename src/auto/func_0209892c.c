/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020996c0();

void func_0209892c(s32 p0, s32 p1) {
    s32 t0 = func_020996c0();
    *(u32 *)((u8 *)t0 + 0x5d8) = p0;
    s32 t1 = func_020996c0();
    *(u16 *)((u8 *)t1 + 0x5d4) = p1;
}

#pragma thumb reset
