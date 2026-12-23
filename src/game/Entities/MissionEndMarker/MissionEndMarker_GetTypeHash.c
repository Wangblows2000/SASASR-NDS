/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sMissionEndMarkerTypeHashGuard[];
extern u8 sMissionEndMarkerTypeHash[];
extern u8 data_021046f8[];
s32 NameHash_FromString();

void MissionEndMarker_GetTypeHash(u8 *p0, s32 p1) {
    u32 t0 = *(u32 *)sMissionEndMarkerTypeHashGuard;
    if ((t0 & 1) == 0) {
        s32 t1 = NameHash_FromString(sMissionEndMarkerTypeHash, data_021046f8);
        *(u32 *)sMissionEndMarkerTypeHash = t1;
        u32 t2 = *(u32 *)sMissionEndMarkerTypeHashGuard;
        *(u32 *)sMissionEndMarkerTypeHashGuard = (t2 | 1);
    }
    u32 t3 = *(u32 *)sMissionEndMarkerTypeHash;
    *(u32 *)p0 = t3;
}

#pragma thumb reset
