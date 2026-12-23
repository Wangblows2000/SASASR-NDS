/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Rumble_Start();

void Rumble_PlayDriftStart(void) {
    Rumble_Start(1, 7, 0x96, 4);
}

#pragma thumb reset
