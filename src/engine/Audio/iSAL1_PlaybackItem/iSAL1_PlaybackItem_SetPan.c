/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_PlaybackItem_SetPan(u8 *p0, u8 *p1) {
    *(u32 *)((u8 *)p0 + 0x60) = *(u32 *)p1;
    *(u8 *)((u8 *)p0 + 0x75) = 1;
    return 0;
}

#pragma thumb reset
