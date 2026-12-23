/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_Gamestats2Shutdown();

void DWCi_RankingSessionShutdown(void) {
    DWCi_Gamestats2Shutdown();
}

#pragma thumb reset
