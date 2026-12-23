/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 HudWinStars_RequestStars();
extern u8 gHudWinStars[];

void MissionCollectMode_OnCollectibleCollected(s32 p0) {
    s32 t0 = (*(u32 *)((u8 *)p0 + 0x218) - 0x1);
    *(u32 *)((u8 *)p0 + 0x218) = t0;
    HudWinStars_RequestStars(*(u32 *)gHudWinStars, 5, t0);
}

#pragma thumb reset
