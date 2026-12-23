/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 LeaderboardEntry_CompareLastUpdate(u8 *p0, u8 *p1) {
    return (*(u32 *)((u8 *)p1 + 0x34) - *(u32 *)((u8 *)p0 + 0x34));
}

#pragma thumb reset
