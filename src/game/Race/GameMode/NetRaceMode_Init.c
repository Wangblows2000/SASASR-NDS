#include <nitro/types.h>
#pragma thumb on
typedef struct { u8 a; u8 b; } UnkPair_02023b04;
extern UnkPair_02023b04 kNetRaceCounterFlags;
extern u8 *gGameData;
extern u8 *gRace;
extern u8 *gRacers[];
void Hud_AddElement(void *, s32, void *);
typedef struct { u8 pad[8]; u8 *f8; u8 fc; } UnkStruct_02023b04;
void NetRaceMode_Init(UnkStruct_02023b04 *p) {
    UnkPair_02023b04 tmp;
    s32 i;
    for (i = 0; i < *(s32 *)(gGameData + 0xb0c); i++) {
        p->f8 = gRacers[i];
        if (*(s32 *)(p->f8 + 0x834) == 0) break;
    }
    p->fc = 0;
    Hud_AddElement(*(void **)(gRace + 0x4c), 9, NULL);
    tmp = kNetRaceCounterFlags;
    Hud_AddElement(*(void **)(gRace + 0x4c), 1, &tmp);
    Hud_AddElement(*(void **)(gRace + 0x4c), 7, NULL);
    Hud_AddElement(*(void **)(gRace + 0x4c), 0, NULL);
}
#pragma thumb reset
