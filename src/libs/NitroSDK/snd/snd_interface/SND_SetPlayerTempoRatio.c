/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SNDi_SetPlayerParam();

void SND_SetPlayerTempoRatio(s32 p0, s32 p1) {
    SNDi_SetPlayerParam(p0, 0x1a, p1, 2);
}

#pragma thumb reset
