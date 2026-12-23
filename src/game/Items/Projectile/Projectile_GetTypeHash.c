/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sProjectileTypeHashGuard[];
extern u8 sProjectileTypeHash[];
extern u8 data_02104ab0[];
s32 NameHash_FromString();

void Projectile_GetTypeHash(u8 *p0) {
    if ((*(u32 *)sProjectileTypeHashGuard & 1) == 0) {
        s32 t0 = NameHash_FromString(sProjectileTypeHash, data_02104ab0);
        *(u32 *)sProjectileTypeHash = t0;
        *(u32 *)sProjectileTypeHashGuard = (*(u32 *)sProjectileTypeHashGuard | 1);
    }
    *(u32 *)p0 = *(u32 *)sProjectileTypeHash;
}

#pragma thumb reset
