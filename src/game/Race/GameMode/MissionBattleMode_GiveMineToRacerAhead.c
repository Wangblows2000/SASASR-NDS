#include <nitro/types.h>
#include <w13/rand.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    u8 *f8;
    u8 padc[0x230 - 0xc];
    s32 f230;
} UnkObj_02023270;

extern u8 *gRace;
extern u8 *gTrack;
extern u8 *gRacers[];
extern UnkRand_w13 gRandom;
s32 Racer_GetPathDistance(u8 *);
void Racer_SetPickup(u8 *, s32, s32);

void MissionBattleMode_GiveMineToRacerAhead(UnkObj_02023270 *o) {
    s32 base;
    s32 bestk;
    u8 *best;
    s32 bestd;
    s32 i;
    u8 *e;
    s32 d;
    s32 k;

    if (o->f230 > 0) {
        o->f230--;
        return;
    }
    base = Racer_GetPathDistance(o->f8);
    bestk = 0;
    best = NULL;
    bestd = 0;
    for (i = 0; i < *(s32 *)(gRace + 0x774); i++) {
        e = gRacers[i];
        if (e == o->f8) {
            continue;
        }
        if (*(s32 *)(e + 0x834) != 1) {
            continue;
        }
        if (e[0xacc] != 0) {
            continue;
        }
        if (*(s32 *)(e + 0x838) == 1) {
            continue;
        }
        d = Racer_GetPathDistance(e) - base;
        k = *(s32 *)(e + 0xb54);
        if (d < 0) {
            d += *(s32 *)(gTrack + 0x2720);
        }
        if (best == NULL || d < bestd || (d == bestd && k < bestk)) {
            best = e;
            bestd = d;
            bestk = k;
        }
    }
    if (best != NULL && *(s32 *)(best + 0x938) == 0) {
        Racer_SetPickup(best, 13, 0);
        o->f230 = Rand32_w13(&gRandom, 0x78) + 0x78;
    }
}

#pragma thumb reset
