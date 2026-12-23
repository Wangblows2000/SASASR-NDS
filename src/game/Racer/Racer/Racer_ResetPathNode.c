/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gTrack[];
s32 Track_FindNearestPathNode();

void Racer_ResetPathNode(s32 p0) {
    s32 t0 = Track_FindNearestPathNode(*(u32 *)gTrack, ((u8 *)p0 + 0x4));
    *(u32 *)((u8 *)p0 + 0xb50) = t0;
}

#pragma thumb reset
