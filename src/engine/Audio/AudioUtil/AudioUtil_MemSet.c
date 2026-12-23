/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 memset();

void AudioUtil_MemSet(void) {
    memset();
}

#pragma thumb reset
