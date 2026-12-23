/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sTrackTypeHashGuard[];
extern u8 sTrackTypeHash[];
extern u8 data_02106efc[];
s32 NameHash_FromString();

void Track_GetTypeHash(u8 *p0) {
    if ((*(u32 *)sTrackTypeHashGuard & 1) == 0) {
        s32 t0 = NameHash_FromString(sTrackTypeHash, data_02106efc);
        *(u32 *)sTrackTypeHash = t0;
        *(u32 *)sTrackTypeHashGuard = (*(u32 *)sTrackTypeHashGuard | 1);
    }
    *(u32 *)p0 = *(u32 *)sTrackTypeHash;
}

#pragma thumb reset
