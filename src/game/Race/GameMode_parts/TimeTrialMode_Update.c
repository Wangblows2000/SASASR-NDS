#include <nitro/types.h>
#include "game/Race/GameMode.h"
#include "game/HUD/Hud.h"
#include "game/Race/Race.h"
#include "game/Results/ResultsPanel.h"

typedef struct UnkStruct_02030c44_Race_SetState UnkStruct_02030c44_Race_SetState;

#pragma thumb on

void TimeTrialMode_Update(void) {
    if (((u8 * (*)(void *))Race_GetLocalRacer)((*(u8 * *)&gRace))[0xacc] != 0) {
        (*(u8 * *)&gRace)[0x785] = 1;
        Race_SetState((UnkStruct_02030c44_Race_SetState *)(*(u8 * *)&gRace), 3);
        ((void (*)(void *))Hud_HideOverlays)(*(void **)((*(u8 * *)&gRace) + 0x4c));
        ResultsPanel_Open(*(void **)((*(u8 * *)&gRace) + 0x58), 1);
    }
}

#pragma thumb reset
