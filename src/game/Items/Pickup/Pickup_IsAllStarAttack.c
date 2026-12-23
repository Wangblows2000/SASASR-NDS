/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Pickup_IsAllStarAttack(s32 p0) {
    if ((s32)p0 > 0x15) {
        if ((s32)p0 < 0x21) {
            return 1;
        }
    }
    return 0;
}

#pragma thumb reset
