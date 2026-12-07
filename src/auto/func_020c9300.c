/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020cb444();
s32 func_020cb45c();

void func_020c9300(s32 p0, s32 p1, s32 p2, s32 p3) {
    func_020cb444(((u8 *)p0 + 0x64), (*(u32 *)((u8 *)p0 + 0xac) + (s32)p3), 0);
    func_020cb45c(((u8 *)p0 + 0x64), p1, p2);
}

#pragma thumb reset
