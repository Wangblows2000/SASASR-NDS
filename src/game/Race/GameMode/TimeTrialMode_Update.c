#include <nitro/types.h>

#pragma thumb on

extern u8 *gRace;
u8 *Race_GetLocalRacer(void *);
void Race_SetState(void *, s32);
void Hud_HideOverlays(void *);
void ResultsPanel_Open(void *, s32);

void TimeTrialMode_Update(void) {
    if (Race_GetLocalRacer(gRace)[0xacc] != 0) {
        gRace[0x785] = 1;
        Race_SetState(gRace, 3);
        Hud_HideOverlays(*(void **)(gRace + 0x4c));
        ResultsPanel_Open(*(void **)(gRace + 0x58), 1);
    }
}

#pragma thumb reset
