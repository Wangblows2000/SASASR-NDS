/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 strcmp();

void AudioUtil_StrCmp(void) {
    strcmp();
}

#pragma thumb reset
