/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gRace[];
s32 Race_CountStillRacing();

void MissionBattleMode_DrawFinishedDebugText(void) {
    Race_CountStillRacing(*(u32 *)gRace);
}

#pragma thumb reset
