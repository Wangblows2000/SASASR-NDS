#include <nitro/types.h>
#pragma thumb on
extern u8 *gRace;
extern u8 *gGameData;
void MissionMode_Init(void *);
void Hud_AddMissionElements(void *, s32);
void Race_SetTimer(void *, u32, s32);
void RacerCounters_Set(u32, s32, s32, s32);
typedef struct { u8 pad[8]; u32 f8; } UnkStruct_020227ec;
void MissionAvoidMode_Init(UnkStruct_020227ec *p) {
    MissionMode_Init(p);
    Hud_AddMissionElements(*(void **)(gRace + 0x4c), 8);
    Race_SetTimer(gRace, *(u32 *)(gGameData + 0xb20), 1);
    RacerCounters_Set(p->f8 + 0x7b4, 6, *(s32 *)(gGameData + 0xbc0), 0);
    RacerCounters_Set(p->f8 + 0x7b4, 10, 10, 0);
    gGameData[0xbcc] = 1;
}
#pragma thumb reset
