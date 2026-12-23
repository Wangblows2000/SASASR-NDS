/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 rand();

void AudioUtil_Rand(void) {
    rand();
}

#pragma thumb reset
