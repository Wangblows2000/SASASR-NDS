#include <nitro/types.h>

#pragma thumb on

extern u8 *gRace;
extern u8 *gRacers[];
void Racer_EstimateFinishTime(u8 *, void *);

void GameMode_EstimateAiFinishTimes(void *unused, void *arg) {
    s32 n = *(s32 *)(gRace + 0x774);
    s32 i;
    for (i = 0; i < n; i++) {
        u8 *obj = gRacers[i];
        if (obj[0xacc] == 0 && *(u32 *)(obj + 0x834) != 0) {
            Racer_EstimateFinishTime(obj, arg);
        }
    }
}

#pragma thumb reset
