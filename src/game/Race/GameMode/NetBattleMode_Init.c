#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    u8 *f8;
    u8 padc[4];
    s32 f10[4];
    s32 f20;
    s32 f24[4];
} UnkObj_020242f0;

extern u8 *gGameData;
extern u8 *gRace;
extern u8 *gRacers[];
void Hud_AddElement(void *, s32, void *);
void Racer_CreateHealthProps(u8 *);
void Racer_SetHealth(u8 *, s32);

void NetBattleMode_Init(UnkObj_020242f0 *o) {
    s32 i;
    u8 *e;

    for (i = 0; i < *(s32 *)(gGameData + 0xb0c); i++) {
        o->f8 = gRacers[i];
        if (*(s32 *)(o->f8 + 0x834) == 0) {
            break;
        }
    }
    Hud_AddElement(*(void **)(gRace + 0x4c), 7, NULL);
    *(s32 *)(gGameData + 0xb10) = 0;
    for (i = 0; i < 4; i++) {
        o->f10[i] = 3;
        o->f24[i] = i;
    }
    gGameData[0xbcb] = 1;
    *(s32 *)(gGameData + 0xb1c) = 0;
    for (i = 0; i < *(s32 *)(gRace + 0x774); i++) {
        e = gRacers[i];
        Racer_CreateHealthProps(e);
        Racer_SetHealth(e, o->f10[i]);
    }
    gGameData[0xbd5] = 0;
    o->f20 = 0;
}

#pragma thumb reset
