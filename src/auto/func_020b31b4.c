/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209be34();
s32 func_020b4cdc();

void func_020b31b4(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = func_0209be34(p1);
    func_020b4cdc(((u8 *)p0 + 0x4c), t0, ((u32)((((u32)(((s32)(s32)p2 >> 8) << 0x18) >> 0x18) | (0xff00 & ((s32)p2 << 8))) << 0x10) >> 0x10), p3);
}

#pragma thumb reset
