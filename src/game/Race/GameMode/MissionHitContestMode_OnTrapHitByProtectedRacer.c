/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 RacerCounters_Add();
extern u8 gHudWinStars[];
s32 HudWinStars_StartStream();

void MissionHitContestMode_OnTrapHitByProtectedRacer(u8 *p0, s32 p1, s32 p2) {
    *(u32 *)((u8 *)p0 + 0x218) = (*(u32 *)((u8 *)p0 + 0x218) - 0x1);
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    if ((s32)p2 == t0) {
        *(u32 *)((u8 *)p0 + 0x21c) = (*(u32 *)((u8 *)p0 + 0x21c) + 0x1);
        RacerCounters_Add((t0 + 0x7b4), 6, 0xa, 0x218);
        HudWinStars_StartStream(*(u32 *)gHudWinStars, 0xa, 1);
    }
}

#pragma thumb reset
