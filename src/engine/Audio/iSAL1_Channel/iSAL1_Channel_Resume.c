/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_PlaybackItem_Resume();

s32 iSAL1_Channel_Resume(u8 *p0) {
    iSAL1_PlaybackItem_Resume();
    if (*(u32 *)((u8 *)p0 + 0x7c) != 6) {
        return 5;
    }
    *(u32 *)((u8 *)p0 + 0x7c) = 4;
    return 0;
}

#pragma thumb reset
