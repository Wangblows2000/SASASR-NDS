/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 memcpy();

void AudioUtil_MemCpy(void) {
    memcpy();
}

#pragma thumb reset
