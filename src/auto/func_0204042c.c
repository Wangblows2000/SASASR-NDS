/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02043668();

void func_0204042c(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = func_02043668(*(u32 *)((u8 *)p0 + 0x8), ((u8 *)p2 + 0xc), ((u32)((s32)p1 << 0x10) >> 0x10));
    *(u32 *)((u8 *)t0 + 0x8) = p1;
}

#pragma thumb reset
