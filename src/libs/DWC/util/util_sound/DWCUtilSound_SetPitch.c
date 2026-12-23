/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_sound[];
s32 NNS_SndPlayerSetTrackPitch();

void DWCUtilSound_SetPitch(s32 p0, s32 p1) {
    NNS_SndPlayerSetTrackPitch((*(u32 *)sWork_util_sound + 0xa0), p0, p1);
}

#pragma thumb reset
