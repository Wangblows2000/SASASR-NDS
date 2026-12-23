/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_PlaybackItem_Update();

s32 iSAL1_Streamer_Update(void) {
    iSAL1_PlaybackItem_Update();
    return 0;
}

#pragma thumb reset
