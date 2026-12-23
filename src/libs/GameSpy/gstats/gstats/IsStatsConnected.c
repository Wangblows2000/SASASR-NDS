/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sXcodeKey_gstats[];

s32 IsStatsConnected(void) {
    if (*(u32 *)((u8 *)sXcodeKey_gstats + 0x4) != -1) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
