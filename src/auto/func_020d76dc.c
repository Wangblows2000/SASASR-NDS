/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d76dc(s32 p0) {
    return *(u32 *)((u8 *)((s32)p0 << 2) + 0x2fffda0);
}

#pragma thumb reset
