/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Rumble_Start();

void Rumble_PlayLightHit(void) {
    Rumble_Start(2, 0xf, 0x96, 8);
}

#pragma thumb reset
