/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 RaceResults_GetStandingChange(s32 p0, s32 p1) {
    if ((u32)*(u32 *)((u8 *)p0 + 0x33c) < (u32)1) {
        return 0;
    }
    s32 v0;
    if ((u32)(s32)p1 < (u32)*(u32 *)((u8 *)p0 + 0x1ac)) {
        v0 = *(u32 *)((u8 *)((s32)p0 + ((s32)p1 << 5)) + 0x1b8);
    } else {
        v0 = 0;
    }
    s32 v1 = (s32)p0;
    if ((u32)(s32)p1 < (u32)*(u32 *)((u8 *)p0 + 0x270)) {
        v1 = *(u32 *)((u8 *)(v1 + ((s32)p1 << 5)) + 0x27c);
    } else {
        v1 = 0;
    }
    return (v0 - v1);
}

#pragma thumb reset
