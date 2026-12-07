/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c1ae8(s32 p0, s32 p1) {
    return *(u16 *)((u8 *)p0 + ((s32)p1 << 1));
}

#pragma thumb reset
