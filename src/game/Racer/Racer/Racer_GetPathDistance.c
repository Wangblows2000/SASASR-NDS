/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gTrack[];

s32 Racer_GetPathDistance(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0xb50);
    if (t0 == 0) {
        return *(u32 *)((u8 *)*(u32 *)gTrack + 0x2720);
    }
    return *(u32 *)((u8 *)(*(u32 *)*(u32 *)((u8 *)*(u32 *)gTrack + 0x2658) + (t0 << 5)) + 0x1c);
}

#pragma thumb reset
