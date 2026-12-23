#include <nitro/types.h>
#pragma thumb on
extern void *gHudWinStars;
void RacerCounters_Add(u32, s32, s32);
void HudWinStars_StartStream(void *, s32, s32);
typedef struct { u8 pad[8]; u32 f8; u8 padc[0x218 - 0xc]; s32 f218; s32 f21c; } UnkStruct_020235a4;
void MissionHitContestMode_OnTrapHitByProjectile(UnkStruct_020235a4 *p, s32 a, u8 *b) {
    p->f218--;
    if (*(u32 *)(b + 0x50) == p->f8) {
        p->f21c++;
        RacerCounters_Add(p->f8 + 0x7b4, 6, 10);
        HudWinStars_StartStream(gHudWinStars, 10, 1);
    }
}
#pragma thumb reset
