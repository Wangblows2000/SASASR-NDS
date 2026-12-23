#include <nitro/types.h>
#pragma thumb on
extern u8 *gRace;
extern u8 *gRacers[];
void Race_CountStillRacing(void *);
void Race_SetTimer(void *, s32, s32);
void Race_SetState(void *, s32);
void Hud_HideOverlays(void *);
void ResultsPanel_Open(void *, u32);
void Race_SendRacerResult(void *, u8 *);
typedef struct { u8 pad[8]; u8 *f8; } UnkStruct_02023b90;
void NetRaceMode_Update(UnkStruct_02023b90 *p) {
    s32 i;
    Race_CountStillRacing(gRace);
    for (i = 0; i < *(s32 *)(gRace + 0x774); i++) {
        u8 *e = gRacers[i];
        if (e[0xacc] != 0) {
            if (gRace[0x785] == 0) {
                gRace[0x785] = 1;
                Race_SetTimer(gRace, 0x708, 0);
            }
            if (e == p->f8) {
                Race_SetState(gRace, 3);
                Hud_HideOverlays(*(void **)(gRace + 0x4c));
                ResultsPanel_Open(*(void **)(gRace + 0x58), *(u32 *)(e + 0xb58));
                Race_SendRacerResult(gRace, e);
            }
        }
    }
}
#pragma thumb reset
