#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    u8 *f8;
    u8 padc[0x206];
    u8 f212;
} UnkStruct_0202156c;

extern u8 *gGameData;
extern void *gMissionResult;
void MissionResult_SetMissionId(void *, u32);
void MissionResult_SetCharacter(void *, u32);
void MissionResult_SetDistance(void *, s32);
void MissionResult_SetStars(void *, u32);
void MissionResult_SetWasQuit(void *, s32);
void MissionResult_SetFailed(void *, u8);

void MissionMode_StoreResult(UnkStruct_0202156c *p) {
    u32 v = *(u32 *)(p->f8 + 0x7e0);
    MissionResult_SetMissionId(gMissionResult, *(u32 *)(gGameData + 0xb98));
    MissionResult_SetCharacter(gMissionResult, *(u32 *)(p->f8 + 0x83c));
    MissionResult_SetDistance(gMissionResult, *(s32 *)(p->f8 + 0x7b8) >> 12);
    MissionResult_SetStars(gMissionResult, v);
    MissionResult_SetWasQuit(gMissionResult, 0);
    MissionResult_SetFailed(gMissionResult, p->f212);
}

#pragma thumb reset
