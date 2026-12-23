/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SegaMiles_Award();

void ScriptRace_AwardMiles(void) {
    SegaMiles_Award();
}

#pragma thumb reset
