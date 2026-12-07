/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211dd00[];
s32 func_02074414();
s32 func_0207445c();

void func_02073e8c(s32 p0, s32 p1, s32 p2) {
    func_02074414((*(u32 *)((u8 *)data_0211dd00 + 0x8) + ((s32)p1 << 8)), 0x100, p0);
    func_0207445c(p0, p1, p2);
}

#pragma thumb reset
