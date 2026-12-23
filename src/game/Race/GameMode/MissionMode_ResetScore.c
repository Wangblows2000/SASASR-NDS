/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 RacerCounters_Set();

void MissionMode_ResetScore(u8 *p0) {
    RacerCounters_Set((*(u32 *)((u8 *)p0 + 0x8) + 0x7b4), 0, 0, 1);
    RacerCounters_Set((*(u32 *)((u8 *)p0 + 0x8) + 0x7b4), 6, 0, 1);
    RacerCounters_Set((*(u32 *)((u8 *)p0 + 0x8) + 0x7b4), 0xa, 0, 1);
}

#pragma thumb reset
