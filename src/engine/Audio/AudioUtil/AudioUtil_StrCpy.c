/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 strcpy();

void AudioUtil_StrCpy(void) {
    strcpy();
}

#pragma thumb reset
