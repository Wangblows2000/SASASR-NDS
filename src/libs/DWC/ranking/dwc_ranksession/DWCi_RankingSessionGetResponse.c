/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_Gamestats2GetResponse();

void DWCi_RankingSessionGetResponse(void) {
    DWCi_Gamestats2GetResponse();
}

#pragma thumb reset
