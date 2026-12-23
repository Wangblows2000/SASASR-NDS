/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 strncpy();

void AudioUtil_StrNCpy(void) {
    strncpy();
}

#pragma thumb reset
