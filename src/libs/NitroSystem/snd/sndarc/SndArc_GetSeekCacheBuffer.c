/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sCurrent[];

s32 SndArc_GetSeekCacheBuffer(void) {
    return *(u32 *)(*(u32 *)sCurrent + 0x88);
}

#pragma thumb reset
