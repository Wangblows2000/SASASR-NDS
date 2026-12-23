/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_PlaybackItem_GetPlaybackType(s32 p0) {
    return *(s8 *)((u8 *)p0 + 0x38);
}

#pragma thumb reset
