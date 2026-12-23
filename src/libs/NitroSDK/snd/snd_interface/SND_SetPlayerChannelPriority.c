/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SNDi_SetPlayerParam();

void SND_SetPlayerChannelPriority(s32 p0, s32 p1) {
    SNDi_SetPlayerParam(p0, 4, p1, 1);
}

#pragma thumb reset
