/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void TrackTimes_ClearBestLap(s32 p0, s32 p1) {
    if ((u32)(s32)p1 < (u32)0x18) {
        *(u16 *)((u8 *)p0 + ((s32)p1 << 2)) = 0;
        *(u8 *)((u8 *)((s32)p0 + ((s32)p1 << 2)) + 0x2) = 0;
        *(u8 *)((u8 *)((s32)p0 + ((s32)p1 << 2)) + 0x3) = 0;
    }
}

#pragma thumb reset
