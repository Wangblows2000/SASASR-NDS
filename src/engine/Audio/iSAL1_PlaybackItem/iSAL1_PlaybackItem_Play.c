/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_PlaybackItem_UpdateFromGroups();

s32 iSAL1_PlaybackItem_Play(u8 *p0) {
    iSAL1_PlaybackItem_UpdateFromGroups();
    if (*(u32 *)((u8 *)p0 + 0x34) == 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
