#include <nitro/types.h>

#pragma thumb on

void DWCi_Gamestats2Initialize(s32 mode, u8 *cfg);

void DWCi_RankingSessionInitialize(BOOL v, u8 *cfg) {
    s32 mode;
    switch (v) {
    default:
        mode = 0;
        break;
    case FALSE:
        mode = 1;
        break;
    }
    DWCi_Gamestats2Initialize(mode, cfg);
}

#pragma thumb reset
