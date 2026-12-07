/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020208e0();
s32 func_020215d0();

void func_02021a24(u8 *p0) {
    func_020208e0((*(u32 *)((u8 *)p0 + 0x8) + 0x7b4), 6, (0xb - *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x8) + 0xb58)), 1);
    func_020215d0(p0, 0);
}

#pragma thumb reset
