/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Rumble_Start();

void Rumble_PlayBoost(void) {
    Rumble_Start(1, 0xf, 0x12c, 0x14);
}

#pragma thumb reset
