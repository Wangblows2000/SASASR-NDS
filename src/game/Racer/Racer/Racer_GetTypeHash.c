/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sRacerTypeHashGuard[];
extern u8 sRacerTypeHash[];
extern u8 data_02106008[];
s32 NameHash_FromString();

void Racer_GetTypeHash(u8 *p0) {
    if ((*(u32 *)sRacerTypeHashGuard & 1) == 0) {
        s32 t0 = NameHash_FromString(sRacerTypeHash, data_02106008);
        *(u32 *)sRacerTypeHash = t0;
        *(u32 *)sRacerTypeHashGuard = (*(u32 *)sRacerTypeHashGuard | 1);
    }
    *(u32 *)p0 = *(u32 *)sRacerTypeHash;
}

#pragma thumb reset
