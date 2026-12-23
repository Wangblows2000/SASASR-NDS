#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 a;
    u8 b;
} UnkPair_020209f8;

typedef struct {
    u8 pad0[4];
    u32 f4;
    u8 f8;
} UnkStruct_020209f8;

extern UnkPair_020209f8 kRaceCounterFlags;
extern u8 *gRace;
extern u8 *gGameData;
void Hud_AddElement(void *, s32, void *);

void RaceMode_Init(UnkStruct_020209f8 *p) {
    UnkPair_020209f8 tmp;
    p->f8 = 0;
    tmp = kRaceCounterFlags;
    Hud_AddElement(*(void **)(gRace + 0x4c), 1, &tmp);
    Hud_AddElement(*(void **)(gRace + 0x4c), 2, NULL);
    Hud_AddElement(*(void **)(gRace + 0x4c), 9, NULL);
    Hud_AddElement(*(void **)(gRace + 0x4c), 7, NULL);
    Hud_AddElement(*(void **)(gRace + 0x4c), 0, NULL);
    p->f4 = *(u32 *)(gGameData + 0xb20);
}

#pragma thumb reset
