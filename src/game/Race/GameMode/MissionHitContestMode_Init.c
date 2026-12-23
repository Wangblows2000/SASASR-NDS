#include <nitro/types.h>
#pragma thumb on
extern u8 *gRace;
extern u8 *gGameData;
void MissionMode_Init(void *);
void Hud_AddMissionElements(void *, s32);
void Race_SetTimer(void *, u32, s32);
void MissionHitContestMode_Init(u8 *p) {
    gGameData[0xbcb] = 1;
    *(u32 *)(p + 0x214) = 0;
    *(u32 *)(p + 0x218) = 0;
    *(u32 *)(p + 0x21c) = 0;
    MissionMode_Init(p);
    p[0x211] = 0;
    Race_SetTimer(gRace, *(u32 *)(gGameData + 0xb20), 1);
    Hud_AddMissionElements(*(void **)(gRace + 0x4c), 11);
}
#pragma thumb reset
