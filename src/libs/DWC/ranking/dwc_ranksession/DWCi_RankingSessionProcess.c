/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_Gamestats2Process();

void DWCi_RankingSessionProcess(void) {
    DWCi_Gamestats2Process();
}

#pragma thumb reset
