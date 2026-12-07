/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c1dfc();
s32 func_020c1580();
s32 func_020c1ee8();

void func_020c1ec0(u8 *p0, s32 p1, s32 p2) {
    *(u32 *)((u8 *)p0 + 0x38) = -1;
    *(u32 *)((u8 *)p0 + 0x34) = p2;
    func_020c1dfc(((u8 *)p0 + 0x3c), 1);
    func_020c1580(p0);
    func_020c1ee8(p0, p1);
}

#pragma thumb reset
