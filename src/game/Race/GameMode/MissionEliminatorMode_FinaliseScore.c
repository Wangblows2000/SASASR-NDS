/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 RacerCounters_Set();
s32 MissionMode_UpdateStars();

void MissionEliminatorMode_FinaliseScore(u8 *p0) {
    RacerCounters_Set((*(u32 *)((u8 *)p0 + 0x8) + 0x7b4), 6, (0xb - *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x8) + 0xb58)), 1);
    MissionMode_UpdateStars(p0, 0);
}

#pragma thumb reset
