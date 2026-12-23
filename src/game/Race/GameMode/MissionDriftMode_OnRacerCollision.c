/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void MissionDriftMode_OnRacerCollision(u8 *p0, s32 p1) {
    if ((s32)p1 == *(u32 *)((u8 *)p0 + 0x8)) {
        *(u8 *)((u8 *)p0 + 0x213) = 1;
    }
}

#pragma thumb reset
