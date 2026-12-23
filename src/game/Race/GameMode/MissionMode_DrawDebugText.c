/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MissionMode_unk_02021678();
s32 MissionMode_DrawDebugTimer();

void MissionMode_DrawDebugText(s32 p0) {
    MissionMode_unk_02021678(p0, -32, 7);
    MissionMode_DrawDebugTimer(p0, -32, 8);
}

#pragma thumb reset
