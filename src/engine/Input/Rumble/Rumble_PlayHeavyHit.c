/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Rumble_Start();

void Rumble_PlayHeavyHit(void) {
    Rumble_Start(4, 0xf, 0x96, 0xa);
}

#pragma thumb reset
