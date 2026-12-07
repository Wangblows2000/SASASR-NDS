/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d5208();

s32 func_020c9358(s32 p0, s32 p1, s32 p2, s32 p3) {
    func_020d5208((*(u32 *)((u8 *)p0 + 0xac) + (s32)p3));
    return (s32)p2;
}

#pragma thumb reset
