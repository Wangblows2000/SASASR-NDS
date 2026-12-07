/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ce1a4();

void func_020103a0(u8 *p0, u8 *p1, u8 *p2) {
    s32 t0 = func_020ce1a4(*(u32 *)p1, *(u32 *)p2);
    *(u32 *)p0 = t0;
}

#pragma thumb reset
