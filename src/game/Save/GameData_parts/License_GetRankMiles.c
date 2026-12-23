// data: 0x021040d4-0x021040f0
#include <nitro/types.h>
#include "game/Save/GameData.h"

u32 kLicenseRankMiles[7] = { 0, 250000, 500000, 1000000, 2000000, 3000000, 4000000 };

#pragma thumb on

u32 License_GetRankMiles(s32 i)
{
    if (i >= 7) {
        return kLicenseRankMiles[6];
    }
    if (i < 0) {
        return kLicenseRankMiles[0];
    }
    return kLicenseRankMiles[i];
}

#pragma thumb reset
