/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
s32 func_020d8410();

void func_020dd5d8(s32 p0, s32 p1) {
    s32 t0 = func_020d83fc();
    *(u32 *)((u8 *)p0 + 0x47c) = ((s32)p1 & ~1);
    func_020d8410(t0, 0x47c);
}

#pragma thumb reset
