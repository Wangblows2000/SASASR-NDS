#include <nitro/types.h>

#pragma thumb on

extern u8 kRacePoints[][6];

u8 RaceResults_GetPointsForRank(u32 a, u32 b) {
    if (a < 2 || a > 6) {
        return 0;
    }
    if (b >= a) {
        return 0;
    }
    return kRacePoints[(u8)(a - 2)][b];
}

#pragma thumb reset
