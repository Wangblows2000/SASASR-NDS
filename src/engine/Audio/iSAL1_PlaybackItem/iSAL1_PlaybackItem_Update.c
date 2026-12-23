/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_Item_Update();
s32 iSAL1_PlaybackItem_UpdateFromGroups();

s32 iSAL1_PlaybackItem_Update(s32 p0) {
    iSAL1_Item_Update();
    iSAL1_PlaybackItem_UpdateFromGroups(p0);
    return 0;
}

#pragma thumb reset
