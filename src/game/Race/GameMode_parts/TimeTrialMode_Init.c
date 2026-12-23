#include <nitro/types.h>
#include "game/Race/GameMode.h"
#include "game/HUD/Hud.h"
#include "game/Race/Race.h"
#include "game/Racer/Racer.h"

#pragma thumb on

void TimeTrialMode_Init(TimeTrialMode *p) {
    UnkPair_02020ba0 tmp;
    p->resultsSaved = 0;
    tmp = kTimeTrialCounterFlags;
    Hud_AddElement(*(void **)((*(u8 * *)&gRace) + 0x4c), 1, (s32)&tmp);
    Hud_AddElement(*(void **)((*(u8 * *)&gRace) + 0x4c), 2, (s32)NULL);
    Hud_AddElement(*(void **)((*(u8 * *)&gRace) + 0x4c), 7, (s32)NULL);
    Racer_SetPickup(Race_GetLocalRacer((Race *)(*(u8 * *)&gRace)), 2, 0);
    p->base.previousTimer = *(u32 *)((*(u8 * *)&gGameData) + 0xb20);
}

#pragma thumb reset
