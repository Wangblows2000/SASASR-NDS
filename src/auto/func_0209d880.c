/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020e1294();
s32 func_0209d84c();

void func_0209d880(u8 *p0, s32 p1, s32 p2) {
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    func_020e1294(((s32)((u8 *)p0 + 0x4) + ((4 - ((s32)p2 & 3)) & 3)), p1, p2);
    *(u32 *)p0 = ((u32)(s32)((u8 *)p2 + 0x3) >> 2);
    func_0209d84c(p0);
}

#pragma thumb reset
