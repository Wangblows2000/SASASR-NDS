/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MissionMode_DrawDebugTimer();

void MissionEliminatorMode_DrawDebugText(s32 p0) {
    MissionMode_DrawDebugTimer(p0, -32, 7);
}

#pragma thumb reset
