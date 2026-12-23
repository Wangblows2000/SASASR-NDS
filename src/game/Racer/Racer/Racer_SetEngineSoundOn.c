/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void Racer_SetEngineSoundOn(s32 p0, s32 p1) {
    if ((s32)p1 == 1) {
        *(u8 *)((u8 *)p0 + 0xb7c) = 1;
        return;
    }
    *(u8 *)((u8 *)p0 + 0xb7d) = 1;
}

#pragma thumb reset
