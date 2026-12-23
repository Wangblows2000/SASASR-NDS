/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MissionMode_Init();
extern u8 gRace[];
s32 Hud_AddMissionElements();

void MissionTutorialMode_Init(void) {
    MissionMode_Init();
    Hud_AddMissionElements(*(u32 *)((u8 *)*(u32 *)gRace + 0x4c), 0x10);
}

#pragma thumb reset
