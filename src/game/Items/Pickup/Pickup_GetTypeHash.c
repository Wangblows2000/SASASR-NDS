/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sPickupTypeHashGuard[];
extern u8 sPickupTypeHash[];
extern u8 data_021047c8[];
s32 NameHash_FromString();

void Pickup_GetTypeHash(u8 *p0) {
    if ((*(u32 *)sPickupTypeHashGuard & 1) == 0) {
        s32 t0 = NameHash_FromString(sPickupTypeHash, data_021047c8);
        *(u32 *)sPickupTypeHash = t0;
        *(u32 *)sPickupTypeHashGuard = (*(u32 *)sPickupTypeHashGuard | 1);
    }
    *(u32 *)p0 = *(u32 *)sPickupTypeHash;
}

#pragma thumb reset
