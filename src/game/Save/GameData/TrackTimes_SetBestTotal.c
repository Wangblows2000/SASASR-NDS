/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void TrackTimes_SetBestTotal(s32 p0, s32 p1, s32 p2) {
    if ((u32)(s32)p1 < (u32)0x18) {
        *(u16 *)(((s32)p0 + ((s32)p1 << 2)) + 0x60) = p2;
    }
}

#pragma thumb reset
