/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void TrackTimes_SetBestLapCharacter(s32 p0, s32 p1, s32 p2) {
    if ((u32)(s32)p1 < (u32)0x18) {
        *(u8 *)((u8 *)((s32)p0 + ((s32)p1 << 2)) + 0x3) = p2;
    }
}

#pragma thumb reset
