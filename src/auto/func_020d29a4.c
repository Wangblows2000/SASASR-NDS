/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d752c();
s32 func_020d7550();
s32 func_020d43d8();

void func_020d29a4(s32 p0, s32 p1, s32 p2) {
    func_020d752c(p2, ((s32)((u8 *)p0 + 0x1f) & ~0x1f));
    func_020d7550();
    func_020d43d8(p2, p0, p1);
}

#pragma thumb reset
