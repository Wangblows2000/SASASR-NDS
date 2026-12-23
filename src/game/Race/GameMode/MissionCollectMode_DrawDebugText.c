/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MissionMode_unk_02021674();
s32 MissionMode_DrawDebugTimer();

void MissionCollectMode_DrawDebugText(s32 p0) {
    MissionMode_unk_02021674(p0, -32, 7);
    MissionMode_DrawDebugTimer(p0, -32, 9);
}

#pragma thumb reset
