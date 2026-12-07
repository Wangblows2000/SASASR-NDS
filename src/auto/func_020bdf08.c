/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020bf700();
s32 func_020bf04c();

void func_020bdf08(s32 p0, s32 p1, s32 p2) {
    func_020bf700(((u8 *)p0 + 0x2ec));
    func_020bf04c(((u8 *)p0 + 0x3a4), p1, p2);
}

#pragma thumb reset
