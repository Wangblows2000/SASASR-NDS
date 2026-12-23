/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Racer_GetCompletedLaps(s32 p0) {
    if (*(u32 *)((u8 *)p0 + 0xac4) != 1) {
        return (*(u32 *)((u8 *)p0 + 0xac0) - 0x1);
    }
    return *(u32 *)((u8 *)p0 + 0xac0);
}

#pragma thumb reset
