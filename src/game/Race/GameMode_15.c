#include <nitro/types.h>
#include "game/Race/GameMode.h"
#include "game/HUD/Hud.h"
#include "game/Race/Race.h"
#include "game/Racer/Racer.h"

typedef struct UnkStruct_0202d7a4_Racer_SetHealth UnkStruct_0202d7a4_Racer_SetHealth;

#pragma thumb on

void NetBattleMode_DrawDebugText(void) {
}

void NetBattleMode_DrawFinishedDebugText(void) {
}

void NetBattleMode_OnRacerRespawned(NetBattleMode *p, u8 *e) {
    if (*(s32 *)(e + 0x834) != 2 && e[0xacc] == 0) {
        if (((s32 *)&p->health)[*(s32 *)(e + 0x69c)] > 0) {
            ((s32 *)&p->health)[*(s32 *)(e + 0x69c)]--;
            Racer_SetHealth((UnkStruct_0202d7a4_Racer_SetHealth *)e, ((s32 *)&p->health)[*(s32 *)(e + 0x69c)]);
            if (((s32 *)&p->health)[*(s32 *)(e + 0x69c)] == 0) {
                Racer_FinishRace((Racer *)e, 1, 1);
                e[0x810] = 0;
                e[0xace] = 1;
                Race_CountStillRacing(gRace);
            }
        }
    }
}

void NetBattleMode_unk_02024658(NetBattleMode *p, u8 *e) {
    if (*(s32 *)(e + 0x834) != 2 && e[0xacc] == 0) {
        if (((s32 *)&p->health)[*(s32 *)(e + 0x69c)] > 0) {
            ((s32 *)&p->health)[*(s32 *)(e + 0x69c)]--;
            Racer_SetHealth((UnkStruct_0202d7a4_Racer_SetHealth *)e, ((s32 *)&p->health)[*(s32 *)(e + 0x69c)]);
            if (((s32 *)&p->health)[*(s32 *)(e + 0x69c)] == 0) {
                Racer_FinishRace((Racer *)e, 1, 1);
                e[0x810] = 0;
                e[0xace] = 1;
                Race_CountStillRacing(gRace);
            }
        }
    }
}

s32 NetBattleMode_OnProjectileHit(NetBattleMode *p, u8 *e, u8 *q) {
    if (*(s32 *)(q + 0xa0) == 15) return 0;
    if (*(s32 *)(e + 0x834) == 2) return 0;
    if (e[0xacc] == 0) {
        if (((s32 *)&p->health)[*(s32 *)(e + 0x69c)] > 0) {
            ((s32 *)&p->health)[*(s32 *)(e + 0x69c)]--;
            Racer_SetHealth((UnkStruct_0202d7a4_Racer_SetHealth *)e, ((s32 *)&p->health)[*(s32 *)(e + 0x69c)]);
            if (((s32 *)&p->health)[*(s32 *)(e + 0x69c)] == 0) {
                Racer_FinishRace((Racer *)e, 1, 1);
                e[0x810] = 0;
                e[0xace] = 1;
                Race_CountStillRacing(gRace);
            }
        }
    }
    return 0;
}

void NetBattleMode_OnRacerCollision(NetBattleMode *p, u8 *e) {
    if (*(s32 *)(e + 0x834) != 2 && e[0xacc] == 0) {
        if (((s32 *)&p->health)[*(s32 *)(e + 0x69c)] > 0) {
            ((s32 *)&p->health)[*(s32 *)(e + 0x69c)]--;
            Racer_SetHealth((UnkStruct_0202d7a4_Racer_SetHealth *)e, ((s32 *)&p->health)[*(s32 *)(e + 0x69c)]);
            if (((s32 *)&p->health)[*(s32 *)(e + 0x69c)] == 0) {
                Racer_FinishRace((Racer *)e, 1, 1);
                e[0x810] = 0;
                e[0xace] = 1;
                Race_CountStillRacing(gRace);
            }
        }
    }
}

void NetBattleMode_SortRanking(UnkStruct_020247d0 *p) {
    BOOL swapped;
    s32 i;
    do {
        swapped = FALSE;
        for (i = 0; i + 1 < *(s32 *)((*(u8 * *)&gRace) + 0x774); i++) {
            s32 a = p->f24[i];
            s32 b = p->f24[i + 1];
            s32 ta = *(s32 *)(((u8 * *)gRacers)[a] + 0xaa8);
            s32 tb = *(s32 *)(((u8 * *)gRacers)[b] + 0xaa8);
            if (p->f10[a] < p->f10[b] || (p->f10[a] < p->f10[b] && ta < tb)) {
                swapped = TRUE;
                p->f24[i] = b;
                p->f24[i + 1] = a;
            }
        }
    } while (swapped);
}

void NetBattleMode_WriteRacerState(s32 p0, s32 p1, s32 p2) {
    *(u8 *)((u8 *)p1 + 0x3c) = *(u32 *)((u8 *)((s32)p0 + (*(u32 *)((u8 *)p2 + 0x69c) << 2)) + 0x10);
}

void NetBattleMode_ReadRacerState(NetBattleMode *p, u8 *q, u8 *e) {
    if (q[0x3c] != ((s32 *)&p->health)[*(s32 *)(e + 0x69c)]) {
        ((s32 *)&p->health)[*(s32 *)(e + 0x69c)] = q[0x3c];
        Racer_SetHealth((UnkStruct_0202d7a4_Racer_SetHealth *)e, ((s32 *)&p->health)[*(s32 *)(e + 0x69c)]);
        if (((s32 *)&p->health)[*(s32 *)(e + 0x69c)] == 0 && e[0xacc] == 0) {
            Racer_FinishRace((Racer *)e, 1, 1);
            e[0x810] = 0;
            e[0xace] = 1;
            if (e[0x975] == 0) {
                e[0x975] = 1;
                e[0x7e8] = 0;
                Racer_SetHealth((UnkStruct_0202d7a4_Racer_SetHealth *)e, 0);
                e[0x810] = 0;
            }
            if (Race_CountStillRacing((Race *)(*(u8 * *)&gRace)) > 1) {
                Hud_QueueNameMessage((s32)*(void **)((*(u8 * *)&gRace) + 0x4c), 0xe35153f9, *(s32 *)(e + 0xba0) - 100, 60);
            }
        }
    }
}

void NetBattleMode_OnNetRacerFinished(s32 p0, s32 p1, u8 *p2) {
    if (*(u32 *)((u8 *)p2 + 0x14) != 0) {
        if (*(u8 *)((u8 *)p1 + 0xace) == 0) {
            *(u32 *)((u8 *)((s32)p0 + (*(u32 *)((u8 *)p1 + 0x69c) << 2)) + 0x10) = 0;
        }
    }
}

void GameMode_OnTrapHitByProjectile(void) {
}

void GameMode_OnTrapHitByProtectedRacer(void) {
}

s32 GameMode_OnTrapHitRacer(void) {
    return 0;
}

void GameMode_OnTrapCreated(void) {
}

void GameMode_OnWallHit(void) {
}

void GameMode_OnLapCompleted(void) {
}

void GameMode_unk_02024954(void) {
}

void GameMode_unk_02024958(void) {
}

void GameMode_unk_0202495c(void) {
}

void GameMode_Start(void) {
}

void GameMode_PreInit(void) {
}

void GameMode_unk_02024968(void) {
}

void GameMode_OnRacerRespawned(void) {
}

void GameMode_OnRacerCollision(void) {
}

void GameMode_OnNetRacerFinished(void) {
}

void MissionMode_AddGate(s32 p0, s32 p1) {
    ((s32 (*)())GateList_Add)(((u8 *)p0 + 0xc), p1);
}

void RaceMode_dtor(void) {
}

s32 _ZdlPv();

s32 RaceMode_deletingDtor(s32 p0) {
    _ZdlPv(p0);
    return (s32)p0;
}

void TimeTrialMode_dtor(void) {
}

s32 TimeTrialMode_deletingDtor(s32 p0) {
    _ZdlPv(p0);
    return (s32)p0;
}

void MissionMode_dtor(void) {
}

s32 MissionMode_deletingDtor(s32 p0) {
    _ZdlPv(p0);
    return (s32)p0;
}

void MissionRaceMode_dtor(void) {
}

s32 MissionRaceMode_deletingDtor(s32 p0) {
    _ZdlPv(p0);
    return (s32)p0;
}

void MissionEliminatorMode_dtor(void) {
}

s32 MissionEliminatorMode_deletingDtor(s32 p0) {
    _ZdlPv(p0);
    return (s32)p0;
}

void MissionTimedGatesMode_dtor(void) {
}

s32 MissionTimedGatesMode_deletingDtor(s32 p0) {
    _ZdlPv(p0);
    return (s32)p0;
}

void MissionGatesMode_dtor(void) {
}

s32 MissionGatesMode_deletingDtor(s32 p0) {
    _ZdlPv(p0);
    return (s32)p0;
}

void MissionDriftMode_dtor(void) {
}

s32 MissionDriftMode_deletingDtor(s32 p0) {
    _ZdlPv(p0);
    return (s32)p0;
}

void MissionCollectMode_dtor(void) {
}

s32 MissionCollectMode_deletingDtor(s32 p0) {
    _ZdlPv(p0);
    return (s32)p0;
}

void MissionAvoidMode_dtor(void) {
}

s32 MissionAvoidMode_deletingDtor(s32 p0) {
    _ZdlPv(p0);
    return (s32)p0;
}

void MissionBattleMode_dtor(void) {
}

s32 MissionBattleMode_deletingDtor(s32 p0) {
    _ZdlPv(p0);
    return (s32)p0;
}

void MissionHitContestMode_dtor(void) {
}

s32 MissionHitContestMode_deletingDtor(s32 p0) {
    _ZdlPv(p0);
    return (s32)p0;
}

void NetMode_dtor(void) {
}

s32 NetMode_deletingDtor(s32 p0) {
    _ZdlPv(p0);
    return (s32)p0;
}

void NetRaceMode_dtor(void) {
}

s32 NetRaceMode_deletingDtor(s32 p0) {
    _ZdlPv(p0);
    return (s32)p0;
}

void NetEliminatorMode_dtor(void) {
}

s32 NetEliminatorMode_deletingDtor(s32 p0) {
    _ZdlPv(p0);
    return (s32)p0;
}

void NetBattleMode_dtor(void) {
}

s32 NetBattleMode_deletingDtor(s32 p0) {
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset

