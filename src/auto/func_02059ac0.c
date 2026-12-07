/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020567ac();

s32 func_02059ac0(s32 p0) {
    s32 t0 = func_020567ac(1, 0x20800, 1);
    *(u32 *)((u8 *)p0 + 0x214) = t0;
    return 0;
}

#pragma thumb reset
