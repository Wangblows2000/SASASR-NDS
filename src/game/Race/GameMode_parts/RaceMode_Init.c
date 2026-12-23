#include <nitro/types.h>
#include "game/Race/GameMode.h"
#include "game/HUD/Hud.h"

#pragma thumb on

void RaceMode_Init(RaceMode *p) {
    UnkPair_020209f8 tmp;
    p->unk_8 = 0;
    tmp = kRaceCounterFlags;
    Hud_AddElement(*(void **)((*(u8 * *)&gRace) + 0x4c), 1, (s32)&tmp);
    Hud_AddElement(*(void **)((*(u8 * *)&gRace) + 0x4c), 2, (s32)NULL);
    Hud_AddElement(*(void **)((*(u8 * *)&gRace) + 0x4c), 9, (s32)NULL);
    Hud_AddElement(*(void **)((*(u8 * *)&gRace) + 0x4c), 7, (s32)NULL);
    Hud_AddElement(*(void **)((*(u8 * *)&gRace) + 0x4c), 0, (s32)NULL);
    p->base.previousTimer = *(u32 *)((*(u8 * *)&gGameData) + 0xb20);
}

#pragma thumb reset
