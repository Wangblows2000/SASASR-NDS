/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_PlaybackItem_SetMuted(s32 p0, s32 p1) {
    if (*(u8 *)((u8 *)p0 + 0x70) != (s32)p1) {
        *(u8 *)((u8 *)p0 + 0x71) = 1;
    }
    *(u8 *)((u8 *)p0 + 0x70) = p1;
    return 0;
}

#pragma thumb reset
