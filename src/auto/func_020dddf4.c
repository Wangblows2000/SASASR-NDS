/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d712c();
s32 func_020d6cf4();
s32 func_020cb3b8();
s32 func_020d60c4();

void func_020dddf4(s32 p0, u8 *p1) {
    if ((s32)p1 == 0) {
        func_020d712c(((u8 *)p0 + 0x20d4), 0, 1);
        func_020d6cf4(((u8 *)p0 + 0x20f8));
        func_020cb3b8(((u8 *)p0 + 0x10));
        return;
    }
    s32 t0 = func_020d60c4(((u8 *)p0 + 0x58), *(u32 *)((u8 *)p1 + 0x8), *(u32 *)p1, *(u32 *)((u8 *)p1 + 0x4));
    if (t0 == 0) {
        *(u32 *)((u8 *)p1 + 0x8) = 0;
        func_020d712c(((u8 *)p0 + 0x20d4), 1, 0);
    }
}

#pragma thumb reset
