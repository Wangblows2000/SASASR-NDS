/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MissionMode_unk_02021674();

void MissionRaceMode_DrawFinishedDebugText(s32 p0) {
    MissionMode_unk_02021674(p0, 0xd, 7);
}

#pragma thumb reset
