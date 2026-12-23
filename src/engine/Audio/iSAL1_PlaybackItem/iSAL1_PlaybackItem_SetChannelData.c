/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_PlaybackItem_SetChannelData(u8 *p0, s32 p1) {
    if ((s32)p1 != 0) {
        *(u32 *)((u8 *)p0 + 0x34) = p1;
        return 0;
    }
    return 1;
}

#pragma thumb reset
