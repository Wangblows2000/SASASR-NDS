/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGameData[];
s32 Rumble_PlayLightHit();

void Script_PlayRumbleTest(void) {
    s32 t0 = *(u32 *)gGameData;
    s32 v1 = 0;
    if (*(u8 *)((u8 *)*(u32 *)gGameData + 0x11c) == 0) {
        *(u8 *)((u8 *)t0 + 0x11c) = 1;
        v1 = 1;
    }
    Rumble_PlayLightHit();
    if (v1 != 0) {
        *(u8 *)((u8 *)*(u32 *)gGameData + 0x11c) = 0;
    }
}

#pragma thumb reset
