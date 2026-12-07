/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0203b000();

void func_020179c4(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = func_0203b000(((u8 *)p0 + 0x50), p2);
    *(u32 *)((u8 *)p0 + 0x50) = t0;
}

#pragma thumb reset
