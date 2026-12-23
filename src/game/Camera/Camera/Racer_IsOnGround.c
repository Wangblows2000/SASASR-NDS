/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Racer_IsOnGround(s32 p0) {
    return *(u8 *)((u8 *)p0 + 0x120);
}

#pragma thumb reset
