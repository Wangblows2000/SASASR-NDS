/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MissionMode_Init();
extern u8 gRace[];
s32 Hud_AddMissionElements();
extern u8 gGameData[];
s32 Race_SetTimer();

void MissionAirTargetMode_Init(s32 p0) {
    MissionMode_Init();
    Hud_AddMissionElements(*(u32 *)((u8 *)*(u32 *)gRace + 0x4c), 9);
    Race_SetTimer(*(u32 *)gRace, *(u32 *)((u8 *)*(u32 *)gGameData + 0xb20), 1);
    *(u8 *)((u8 *)*(u32 *)gGameData + 0xbd5) = 0;
    *(u8 *)((u8 *)p0 + 0x211) = 0;
}

#pragma thumb reset
