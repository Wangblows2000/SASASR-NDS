/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 memcmp();

void AudioUtil_MemCmp(void) {
    memcmp();
}

#pragma thumb reset
