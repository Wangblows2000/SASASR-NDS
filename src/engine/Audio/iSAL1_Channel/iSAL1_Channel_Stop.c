/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_PlaybackItem_Stop();

void iSAL1_Channel_Stop(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x7c) = 2;
    *(u32 *)((u8 *)p0 + 0x80) = 3;
    iSAL1_PlaybackItem_Stop(p0);
}

#pragma thumb reset
