/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c2e28();

void func_020c2e38(s32 p0, s32 p1, s32 p2) {
    s32 t0 = func_020c2e28();
    *(u32 *)((u8 *)t0 + 0x24) = -1;
    *(u32 *)((u8 *)t0 + 0x28) = p1;
    *(u32 *)((u8 *)t0 + 0x2c) = p2;
}

#pragma thumb reset
