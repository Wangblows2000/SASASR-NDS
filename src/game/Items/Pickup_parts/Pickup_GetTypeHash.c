#include <nitro/types.h>
#include "game/Items/Pickup.h"
#include "engine/Core/NameHash.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void Pickup_GetTypeHash(u8 *p0) {
    if ((*(u32 *)((u8 *)&sPickupTypeHashGuard) & 1) == 0) {
        s32 t0 = NameHash_FromString(((u8 *)&sPickupTypeHash), data_021047c8);
        *(u32 *)((u8 *)&sPickupTypeHash) = t0;
        *(u32 *)((u8 *)&sPickupTypeHashGuard) = (*(u32 *)((u8 *)&sPickupTypeHashGuard) | 1);
    }
    *(u32 *)p0 = *(u32 *)((u8 *)&sPickupTypeHash);
}

#pragma thumb reset
