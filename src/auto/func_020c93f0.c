/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c9408();

void func_020c93f0(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = func_020c9408();
    *(u32 *)p0 = t0;
    *(u32 *)((u8 *)p0 + 0x4) = p1;
    *(u32 *)((u8 *)p0 + 0xc) = p2;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
}

#pragma thumb reset
