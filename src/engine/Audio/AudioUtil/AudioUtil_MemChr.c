/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 memchr();

void AudioUtil_MemChr(void) {
    memchr();
}

#pragma thumb reset
