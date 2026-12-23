#include <nitro/types.h>
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "game/Race/RacerCounters.h"

#pragma thumb on

void NetMode_DrawDebugText(void) {
    Race_GetTimer(*(u32 *)((u8 *)&gRace));
}

void NetMode_StorePositions(void) {
    s32 i;
    for (i = 0; i < *(s32 *)((*(u8 * *)&gRace) + 0x774); i++) {
        u8 *e = (u8 *)gRacers[i];
        RacerCounters_Set((UnkStruct_020208e0 *)(e + 0x7b4), 10, *(s32 *)(e + 0xb58), 1);
    }
}
#pragma thumb reset

