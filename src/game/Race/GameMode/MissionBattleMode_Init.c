#include <nitro/types.h>
#pragma thumb on
extern u8 *gRace;
extern u8 *gGameData;
extern u8 *gRacers[];
void MissionMode_Init(void *);
void Hud_AddMissionElements(void *, s32);
void Race_SetTimer(void *, u32, s32);
void Racer_SetAiChaseLocalRacer(u8 *);
void Racer_CreateHealthProps(u8 *);
void Racer_SetHealth(u8 *, s32);
typedef struct {
    u8 pad0[8];
    u8 *f8;
    u8 padc[0x214 - 0xc];
    s32 f214;
    s32 f218[6];
    s32 f230;
} UnkStruct_02022f50;
void MissionBattleMode_Init(UnkStruct_02022f50 *p) {
    s32 i, j;
    MissionMode_Init(p);
    Race_SetTimer(gRace, *(u32 *)(gGameData + 0xb20), 1);
    Hud_AddMissionElements(*(void **)(gRace + 0x4c), 10);
    gGameData[0xbcb] = 1;
    for (i = 0; i < 6; i++) {
        p->f218[i] = 3;
    }
    p->f214 = *(s32 *)(gRace + 0x774);
    p->f230 = 300;
    for (j = 0; j < p->f214; j++) {
        u8 *e = gRacers[j];
        if (e != p->f8 && *(s32 *)(e + 0x834) == 1) {
            Racer_SetAiChaseLocalRacer(e);
        }
        Racer_CreateHealthProps(e);
        Racer_SetHealth(e, p->f218[j]);
    }
}
#pragma thumb reset
