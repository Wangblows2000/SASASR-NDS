/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Racer_GetGhostData(s32 p0) {
    if (*(u32 *)((u8 *)p0 + 0xbf0) != 0) {
        return *(u32 *)((u8 *)p0 + 0xbec);
    }
    return 0;
}

#pragma thumb reset
