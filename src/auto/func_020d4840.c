/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129668[];
s32 _s32_div_f();

void func_020d4840(s32 p0) {
    *(u32 *)((u8 *)data_02129668 + 0x8) = (u32)((u8 *)p0 + -0x2);
    s32 t0 = _s32_div_f(0x1e, ((u8 *)p0 + -0x2));
    *(u32 *)((u8 *)data_02129668 + 0xc) = t0;
    *(u32 *)((u8 *)data_02129668 + 0x10) = 0x1e;
}

#pragma thumb reset
