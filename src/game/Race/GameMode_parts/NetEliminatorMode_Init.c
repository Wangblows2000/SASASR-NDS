#include <nitro/types.h>
#include "base.h"

typedef struct UnkObj_02023e60 UnkObj_02023e60;
typedef struct UnkPair_02023e60 UnkPair_02023e60;

struct UnkPair_02023e60 {
    u8 a;
    u8 b;
};

struct UnkObj_02023e60 {
    u8 pad0[8];
    u8 *f8;
    s32 fc;
    s32 f10;
};

#pragma thumb on

extern u8 *gGameData;
extern u8 *gRace;
extern u8 *gRacers[];
extern UnkPair_02023e60 kNetEliminatorCounterFlags;
void Hud_AddElement(void *, s32, void *);
void Race_SetTimer(u8 *, s32, s32);

void NetEliminatorMode_Init(UnkObj_02023e60 *o) {
    s32 i;
    UnkPair_02023e60 t;

    for (i = 0; i < *(s32 *)(gGameData + 0xb0c); i++) {
        o->f8 = gRacers[i];
        if (*(s32 *)(o->f8 + 0x834) == 0) {
            break;
        }
    }
    Hud_AddElement(*(void **)(gRace + 0x4c), 9, NULL);
    Hud_AddElement(*(void **)(gRace + 0x4c), 7, NULL);
    Hud_AddElement(*(void **)(gRace + 0x4c), 0, NULL);
    t = kNetEliminatorCounterFlags;
    Hud_AddElement(*(void **)(gRace + 0x4c), 1, &t);
    Hud_AddElement(*(void **)(gRace + 0x4c), 5, NULL);
    {
        u8 *g = gGameData;
        if (*(s32 *)(g + 0xb20) == 0 || *(s32 *)(g + 0xb20) == -1) {
            *(s32 *)(g + 0xb20) = 0xe10;
        }
    }
    Race_SetTimer(gRace, *(s32 *)(gGameData + 0xb20), 1);
    *(s32 *)(gGameData + 0xb10) = 0;
    o->fc = 0;
    o->f10 = 0;
}

#pragma thumb reset
