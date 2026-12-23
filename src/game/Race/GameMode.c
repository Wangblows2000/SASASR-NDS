#include <nitro/types.h>
#include "game/Race/GameMode.h"
#include "game/HUD/Hud.h"
#include "game/Race/Race.h"
#include "game/Racer/Racer.h"

#pragma thumb on

void TimeTrialMode_OnTimeOut(void) {
    s32 i;
    for (i = 0; i < *(s32 *)((*(u8 * *)&gRace) + 0x774); i++) {
        u8 *obj = (u8 *)gRacers[i];
        if (obj[0xacc] == 0) {
            Racer_FinishRace((Racer *)obj, 0, 1);
        }
    }
}

void GameMode_UpdateTimeWarning(u8 *p0) {
    s32 t0 = (s32)Race_GetLocalRacer((Race *)*(u32 *)((u8 *)&gRace));
    if (t0 != 0) {
        if (*(u8 *)((u8 *)t0 + 0xacc) == 0) {
            s32 t1 = *(u32 *)((u8 *)p0 + 0x4);
            s32 t2 = ((s32 (*)())Race_GetTimer)(*(u32 *)((u8 *)&gRace), 0xacc);
            *(u32 *)((u8 *)p0 + 0x4) = t2;
            if ((u32)t1 >= (u32)0x12c) {
                if ((u32)t2 < (u32)0x12c) {
                    Hud_QueueMessage(*(u32 *)((u8 *)*(u32 *)((u8 *)&gRace) + 0x4c), 0x5af27599, 0x78);
                }
            }
        }
    }
}

void GameMode_EstimateAiFinishTimes(void *unused, void *arg) {
    s32 n = *(s32 *)((*(u8 * *)&gRace) + 0x774);
    s32 i;
    for (i = 0; i < n; i++) {
        u8 *obj = (u8 *)gRacers[i];
        if (obj[0xacc] == 0 && *(u32 *)(obj + 0x834) != 0) {
            Racer_EstimateFinishTime((Racer *)obj, (s32)arg);
        }
    }
}

#pragma thumb reset

