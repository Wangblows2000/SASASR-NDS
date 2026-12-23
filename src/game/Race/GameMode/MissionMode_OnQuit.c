/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MissionMode_ResetScore();
s32 MissionMode_StoreResult();
extern u8 gMissionResult[];
s32 MissionResult_SetWasQuit();

void MissionMode_OnQuit(s32 p0) {
    MissionMode_ResetScore();
    MissionMode_StoreResult(p0);
    MissionResult_SetWasQuit(*(u32 *)gMissionResult, 1);
}

#pragma thumb reset
