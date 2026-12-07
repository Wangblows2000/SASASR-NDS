/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020bd5d0();
s32 func_020bd7a4();
s32 func_020bc94c();
s32 func_020bd7e4();

void func_020bd958(s32 p0, s32 p1) {
    func_020bd5d0(p0, p1, *(u32 *)((u8 *)p0 + 0x81c));
    func_020bd7a4(p0);
    func_020bc94c(p0, 0, 0);
    func_020bd7e4(p0);
    *(u8 *)((u8 *)p0 + 0x455) = 5;
}

#pragma thumb reset
