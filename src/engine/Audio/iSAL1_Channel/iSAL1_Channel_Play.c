/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_PlaybackItem_Play();

void iSAL1_Channel_Play(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x7c) = 3;
    *(u32 *)((u8 *)p0 + 0x80) = 1;
    iSAL1_PlaybackItem_Play(p0);
}

#pragma thumb reset
