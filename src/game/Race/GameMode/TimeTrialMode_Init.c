#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 a;
    u8 b;
} UnkPair_02020ba0;

typedef struct {
    u8 pad0[4];
    u32 f4;
    u8 f8;
} UnkStruct_02020ba0;

extern UnkPair_02020ba0 kTimeTrialCounterFlags;
extern u8 *gRace;
extern u8 *gGameData;
void Hud_AddElement(void *, s32, void *);
void *Race_GetLocalRacer(void *);
void Racer_SetPickup(void *, s32, s32);

void TimeTrialMode_Init(UnkStruct_02020ba0 *p) {
    UnkPair_02020ba0 tmp;
    p->f8 = 0;
    tmp = kTimeTrialCounterFlags;
    Hud_AddElement(*(void **)(gRace + 0x4c), 1, &tmp);
    Hud_AddElement(*(void **)(gRace + 0x4c), 2, NULL);
    Hud_AddElement(*(void **)(gRace + 0x4c), 7, NULL);
    Racer_SetPickup(Race_GetLocalRacer(gRace), 2, 0);
    p->f4 = *(u32 *)(gGameData + 0xb20);
}

#pragma thumb reset
