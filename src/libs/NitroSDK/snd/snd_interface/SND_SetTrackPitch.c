/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SNDi_SetTrackParam();

void SND_SetTrackPitch(s32 p0, s32 p1, s32 p2) {
    SNDi_SetTrackParam(p0, p1, 0xc, p2, 2);
}

#pragma thumb reset
