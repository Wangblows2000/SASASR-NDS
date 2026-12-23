/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MissionMode_Init();
extern u8 gGameData[];
extern u8 gRace[];
s32 Hud_AddMissionElements();
s32 Race_SetTimer();

void MissionTimedGatesMode_Init(s32 p0) {
    MissionMode_Init();
    *(u32 *)((u8 *)*(u32 *)gGameData + 0xb10) = 1;
    Hud_AddMissionElements(*(u32 *)((u8 *)*(u32 *)gRace + 0x4c), 4);
    Race_SetTimer(*(u32 *)gRace, *(u32 *)((u8 *)*(u32 *)gGameData + 0xb20), 1);
    *(u8 *)((u8 *)p0 + 0x211) = 1;
}

#pragma thumb reset
