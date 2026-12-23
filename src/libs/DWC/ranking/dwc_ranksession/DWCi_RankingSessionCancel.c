/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_Gamestats2Cancel();

void DWCi_RankingSessionCancel(void) {
    DWCi_Gamestats2Cancel();
}

#pragma thumb reset
