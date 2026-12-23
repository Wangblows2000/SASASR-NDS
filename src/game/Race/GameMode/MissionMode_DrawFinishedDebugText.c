/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MissionMode_unk_02021678();
s32 MissionMode_DrawDebugTimer();

void MissionMode_DrawFinishedDebugText(s32 p0) {
    MissionMode_unk_02021678(p0, 3, 0xa);
    MissionMode_DrawDebugTimer(p0, 3, 0xc);
}

#pragma thumb reset
