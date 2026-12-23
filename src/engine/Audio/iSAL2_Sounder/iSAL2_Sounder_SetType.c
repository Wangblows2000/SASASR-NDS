/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_PlaybackItem_SetPlaybackType();
s32 iSAL1_Channel_GetPlaybackType();

s32 iSAL2_Sounder_SetType(s32 p0, s32 p1) {
    iSAL1_PlaybackItem_SetPlaybackType();
    s32 t0 = *(u32 *)((u8 *)p0 + 0xcc);
    if (t0 != 0) {
        s32 t1 = iSAL1_Channel_GetPlaybackType(t0);
        if ((s32)p1 != t1) {
            return 1;
        }
    }
    return 0;
}

#pragma thumb reset
