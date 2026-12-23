#include <nitro/types.h>

#pragma thumb on

extern u8 *gRace;
extern u8 *gRacers[];
void Racer_FinishRace(u8 *, s32, s32);

void RaceMode_OnTimeOut(void) {
    s32 i;
    for (i = 0; i < *(s32 *)(gRace + 0x774); i++) {
        u8 *obj = gRacers[i];
        if (obj[0xacc] == 0) {
            Racer_FinishRace(obj, 0, 0);
            obj[0xace] = 1;
        }
    }
}

#pragma thumb reset
