/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c1b08(s32 p0, s32 p1) {
    return *(u32 *)((u8 *)p0 + ((s32)p1 << 2));
}

#pragma thumb reset
