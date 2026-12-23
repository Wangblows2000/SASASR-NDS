#include <nitro/types.h>
#include "game/Race/GameMode.h"
#include "engine/Audio/STAudio.h"
#include "game/HUD/Hud.h"
#include "game/Items/Pickup.h"
#include "game/Race/Race.h"
#include "game/Racer/Racer.h"

typedef struct UnkStruct_0202d7a4_Racer_SetHealth UnkStruct_0202d7a4_Racer_SetHealth;

#pragma thumb on

void MissionBattleMode_DrawDebugText(s32 p0) {
    ((s32 (*)())MissionMode_unk_02021674)(p0, -32, 7);
}

void MissionBattleMode_FinaliseScore(void) {
}

void MissionBattleMode_DrawFinishedDebugText(void) {
    Race_CountStillRacing((Race *)*(u32 *)((u8 *)&gRace));
}

BOOL MissionBattleMode_OnProjectileHit(UnkObj_02023170 *o, u8 *e, UnkX_02023170 *x) {
    BOOL ret;

    if (o->f8[0xacc] != 0) {
        return TRUE;
    }
    if (x->fa0 == 15) {
        return FALSE;
    }
    ret = FALSE;
    if (e[0xacc] == 0 && o->f218[*(s32 *)(e + 0x69c)] > 0) {
        if (e != o->f8 && x->f50 != o->f8) {
            return ret;
        }
        o->f218[*(s32 *)(e + 0x69c)]--;
        Racer_SetHealth((UnkStruct_0202d7a4_Racer_SetHealth *)e, o->f218[*(s32 *)(e + 0x69c)]);
        if (o->f218[*(s32 *)(e + 0x69c)] == 0) {
            Racer_FinishRace((Racer *)e, 1, 0);
            e[0x810] = 0;
            e[0xace] = 1;
            o->f218[-1]--;
            if (e != o->f8) {
                Hud_QueueNameMessage((s32)*(void **)((*(u8 * *)&gRace) + 0x4c), 0xe35153f9, *(s32 *)(e + 0x83c), 30);
            }
        } else if (x->f50 == o->f8 && *(s32 *)(e + 0x834) == 1) {
            ret = TRUE;
            Racer_SetPickup((Racer *)e, 1, 1);
        }
        Race_CountStillRacing((Race *)(*(u8 * *)&gRace));
    }
    return ret;
}

void MissionBattleMode_OnRacerCollision(void) {
}

#pragma thumb reset

/* w13: 64-bit LCG random context (gRandom) and the g-state at gGameData+0xb0c. */

static inline u32 Rand32_w13(Random *c, u32 max) {
    c->x = c->mul * c->x + c->add;
    if (max == 0) {
        return (u32)(c->x >> 32);
    }
    return (u32)(((c->x >> 32) * max) >> 32);
}

#pragma thumb on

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
    base = Racer_GetPathDistance((s32)o->f8);
    bestk = 0;
    best = NULL;
    bestd = 0;
    for (i = 0; i < *(s32 *)((*(u8 * *)&gRace) + 0x774); i++) {
        e = (u8 *)gRacers[i];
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
        d = Racer_GetPathDistance((s32)e) - base;
        k = *(s32 *)(e + 0xb54);
        if (d < 0) {
            d += *(s32 *)((*(u8 * *)&gTrack) + 0x2720);
        }
        if (best == NULL || d < bestd || (d == bestd && k < bestk)) {
            best = e;
            bestd = d;
            bestk = k;
        }
    }
    if (best != NULL && *(s32 *)(best + 0x938) == 0) {
        Racer_SetPickup((Racer *)best, 13, 0);
        o->f230 = Rand32_w13(&gRandom, 0x78) + 0x78;
    }
}

void MissionBattleMode_OnTimeOut(u8 *p0) {
    Racer_FinishRace((Racer *)*(u32 *)((u8 *)p0 + 0x8), 0, 0);
    STAudio_Play((const char *)0xc1489c3f, 0, 0);
}

s32 MissionHitContestMode_ctor(u8 *p0) {
    *(u32 *)p0 = (u32)MissionMode_vtable;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0x208) = 0;
    *(u8 *)((u8 *)p0 + 0x210) = 0;
    *(u32 *)((u8 *)p0 + 0x20c) = 0;
    *(u8 *)((u8 *)p0 + 0x211) = 0;
    *(u8 *)((u8 *)p0 + 0x212) = 0;
    *(u32 *)p0 = (u32)MissionHitContestMode_vtable;
    return (s32)p0;
}

void MissionHitContestMode_Init(u8 *p) {
    (*(u8 * *)&gGameData)[0xbcb] = 1;
    *(u32 *)(p + 0x214) = 0;
    *(u32 *)(p + 0x218) = 0;
    *(u32 *)(p + 0x21c) = 0;
    MissionMode_Init((MissionMode *)p);
    p[0x211] = 0;
    Race_SetTimer((s32)(*(u8 * *)&gRace), *(u32 *)((*(u8 * *)&gGameData) + 0xb20), 1);
    Hud_AddMissionElements(*(void **)((*(u8 * *)&gRace) + 0x4c), 11);
}
#pragma thumb reset

