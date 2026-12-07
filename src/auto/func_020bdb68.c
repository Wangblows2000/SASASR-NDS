/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020bf834();

s32 func_020bdb68(s32 p0, s32 p1, s32 p2) {
    func_020bf834(((u8 *)p0 + 0x1e0), p1, p2, 0x1e0);
    return (s32)p2;
}

#pragma thumb reset
