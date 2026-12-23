/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MissionMode_unk_02021678();
s32 MissionMode_unk_0202167c();
s32 MissionMode_unk_02021674();
s32 MissionMode_DrawDebugTimer();

void MissionAirTargetMode_DrawDebugText(s32 p0) {
    MissionMode_unk_02021678(p0, -32, 8);
    MissionMode_unk_0202167c(p0, -32, 9);
    MissionMode_unk_02021674(p0, -32, 0xa);
    MissionMode_DrawDebugTimer(p0, -32, 0xb);
}

#pragma thumb reset
