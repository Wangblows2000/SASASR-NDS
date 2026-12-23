/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Racer_GetGhostDataSize(s32 p0) {
    return (*(u32 *)((u8 *)p0 + 0xbf0) << 3);
}

#pragma thumb reset
