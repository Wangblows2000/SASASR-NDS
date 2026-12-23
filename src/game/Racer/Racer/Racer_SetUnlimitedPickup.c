/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Racer_SetPickup();

void Racer_SetUnlimitedPickup(s32 p0, s32 p1) {
    Racer_SetPickup(p0, p1, 1);
    *(u8 *)((u8 *)p0 + 0x87c) = 1;
}

#pragma thumb reset
