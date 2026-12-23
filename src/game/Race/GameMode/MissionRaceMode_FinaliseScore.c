/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MissionMode_ResetScore();
s32 RacerCounters_Set();
s32 MissionMode_UpdateStars();

void MissionRaceMode_FinaliseScore(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    s32 t1 = *(u8 *)((u8 *)*(u32 *)((u8 *)p0 + 0x8) + 0xace);
    if (t1 != 0) {
        MissionMode_ResetScore(p0, t1, 0xace, t0);
        return;
    }
    RacerCounters_Set((t0 + 0x7b4), 6, (0xb - *(u32 *)((u8 *)t0 + 0xb58)), 1);
    MissionMode_UpdateStars(p0, 0);
}

#pragma thumb reset
