/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_PlaybackItem_SetMinMaxDistance(u8 *p0, u8 *p1, u8 *p2) {
    s32 t0 = *(u32 *)p1;
    s32 v1 = 0;
    if (t0 != *(u32 *)((u8 *)p0 + 0x58)) {
        *(u32 *)((u8 *)p0 + 0x58) = t0;
        v1 = 1;
    }
    s32 t2 = *(u32 *)p2;
    s32 v3 = v1;
    if (t2 != *(u32 *)((u8 *)p0 + 0x5c)) {
        *(u32 *)((u8 *)p0 + 0x5c) = t2;
        v3 = 1;
    }
    if (v3 == 1) {
        *(u8 *)((u8 *)p0 + 0x74) = 1;
    }
    return 0;
}

#pragma thumb reset
