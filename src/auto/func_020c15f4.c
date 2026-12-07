/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d5058();

void func_020c15f4(s32 p0, s32 p1, s32 p2) {
    func_020d5058(p0, ((u8 *)p1 + 0x7000400), p2);
}

#pragma thumb reset
