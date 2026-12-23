/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gRace[];
s32 Race_GetTimer();

void NetEliminatorMode_DrawDebugText(void) {
    Race_GetTimer(*(u32 *)gRace);
}

#pragma thumb reset
