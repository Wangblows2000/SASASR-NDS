#include <nitro/types.h>
#include "game/Race/GameMode.h"
#include "game/HUD/Hud.h"
#include "game/Race/Race.h"
#include "game/Racer/Racer.h"
#include "game/Results/ResultsPanel.h"
#ifdef PLATFORM_DC
#include "local_session.h"
#endif

typedef struct UnkStruct_02030c44_Race_SetState UnkStruct_02030c44_Race_SetState;

#pragma thumb on
void NetMode_OnTimeOut(UnkStruct_02023aa8 *p) {
    s32 i;
    for (i = 0; i < *(s32 *)((*(u8 * *)&gRace) + 0x774); i++) {
        u8 *e = (u8 *)gRacers[i];
        if (e[0xacc] == 0) {
            Racer_FinishRace((Racer *)e, 0, 1);
        }
    }
    p->f8[0xace] = 1;
}

void NetMode_FinaliseScore(void) {
}

void NetMode_DrawFinishedDebugText(void) {
}

void NetRaceMode_Init(UnkStruct_02023b04 *p) {
    UnkPair_02023b04 tmp;
    s32 i;
    for (i = 0; i < *(s32 *)((*(u8 * *)&gGameData) + 0xb0c); i++) {
        p->f8 = (u8 *)gRacers[i];
        if (*(s32 *)(p->f8 + 0x834) == 0) break;
    }
    p->fc = 0;
#ifdef PLATFORM_DC
    /* The wireless race had no room for the race time. */
    Hud_AddElement(*(void **)((*(u8 * *)&gRace) + 0x4c), 2, (s32)NULL);
#endif
    Hud_AddElement(*(void **)((*(u8 * *)&gRace) + 0x4c), 9, (s32)NULL);
    tmp = kNetRaceCounterFlags;
    Hud_AddElement(*(void **)((*(u8 * *)&gRace) + 0x4c), 1, (s32)&tmp);
    Hud_AddElement(*(void **)((*(u8 * *)&gRace) + 0x4c), 7, (s32)NULL);
    Hud_AddElement(*(void **)((*(u8 * *)&gRace) + 0x4c), 0, (s32)NULL);
}

void NetRaceMode_Update(UnkStruct_02023b90 *p) {
    s32 i;
    Race_CountStillRacing((Race *)(*(u8 * *)&gRace));
    for (i = 0; i < *(s32 *)((*(u8 * *)&gRace) + 0x774); i++) {
        u8 *e = (u8 *)gRacers[i];
        if (e[0xacc] != 0) {
            if ((*(u8 * *)&gRace)[0x785] == 0) {
                (*(u8 * *)&gRace)[0x785] = 1;
                Race_SetTimer((s32)(*(u8 * *)&gRace), 0x708, 0);
            }
#ifndef PLATFORM_DC
            if (e == p->f8) {
                Race_SetState((UnkStruct_02030c44_Race_SetState *)(*(u8 * *)&gRace), 3);
                ((void (*)(void *))Hud_HideOverlays)(*(void **)((*(u8 * *)&gRace) + 0x4c));
                ResultsPanel_Open(*(void **)((*(u8 * *)&gRace) + 0x58), *(u32 *)(e + 0xb58));
                Race_SendRacerResult((Race *)(*(u8 * *)&gRace), (Racer *)e);
            }
#endif
        }
    }
#ifdef PLATFORM_DC
    /* The results open when both humans are done; the timer then ends the race of the others. */
    if (p->f8[0xacc] != 0 && LocalSession_AreHumansFinished()) {
        Race_SetState((UnkStruct_02030c44_Race_SetState *)(*(u8 * *)&gRace), 3);
        Hud_HideOverlays();
        ResultsPanel_Open(*(void **)((*(u8 * *)&gRace) + 0x58), *(u32 *)(p->f8 + 0xb58));
        LocalMode_SendResults();
        Race_SetTimer((s32)(*(u8 * *)&gRace), 1, 0);
    }
#endif
}
#pragma thumb reset

