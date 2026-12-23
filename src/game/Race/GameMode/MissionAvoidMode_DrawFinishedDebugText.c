/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MissionMode_unk_02021678();
s32 MissionMode_unk_02021674();
s32 MissionMode_DrawDebugTimer();

void MissionAvoidMode_DrawFinishedDebugText(s32 p0) {
    MissionMode_unk_02021678(p0, 0xd, 7);
    MissionMode_unk_02021674(p0, 0xd, 8);
    MissionMode_DrawDebugTimer(p0, 0xd, 9);
}

#pragma thumb reset
