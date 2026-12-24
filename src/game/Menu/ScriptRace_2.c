#include <nitro/types.h>
#ifdef PLATFORM_DC
#include "local_session.h"
#endif
#include "game/Menu/ScriptRace.h"
#include "engine/Resource/ParamFile.h"
#include "engine/Script/ScriptVm.h"
#include "game/Items/Pickup.h"
#include "game/Main/MainLoop.h"
#include "game/Mission/MissionResult.h"
#include "game/Params/FrontEndParams.h"
#include "game/Race/GameMode.h"
#include "game/Results/RaceResults.h"
#include "libs/NitroSDK/std/std_string.h"
#ifdef PLATFORM_DC
#include "local_session.h"
#endif

typedef struct UnkG_0204d254 UnkG_0204d254;
typedef struct UnkG_0204d2ac UnkG_0204d2ac;
typedef struct UnkStruct_02020020 UnkStruct_02020020;
typedef struct UnkStruct_0202069c_RaceResults_NextRace UnkStruct_0202069c_RaceResults_NextRace;
typedef struct UnkSub_0204d254 UnkSub_0204d254;

struct UnkG_0204d2ac { u8 pad[0xacc]; u32 arr[4]; };

struct UnkSub_0204d254 { u32 arr[4]; s32 n; };

struct UnkG_0204d254 { u8 pad[0xacc]; UnkSub_0204d254 sub; };

/* w13: 64-bit LCG random context (gRandom) and the g-state at gGameData+0xb0c. */

static inline u32 Rand32_w13(Random *c, u32 max) {
    c->x = c->mul * c->x + c->add;
    if (max == 0) {
        return (u32)(c->x >> 32);
    }
    return (u32)(((c->x >> 32) * max) >> 32);
}

#pragma thumb on
void ScriptRace_EnsureSonicRacer(void) {
    UnkG_w13 *g = (UnkG_w13 *)gGameData;
    s32 i;
    if (g->n == 6) {
        for (i = 0; i < 6; i++) {
            if (g->vals[i] == 0) {
                return;
            }
        }
        i = Rand32_w13(&gRandom, 5) + 1;
        g->vals[i] = 0;
    }
}
#pragma thumb reset

/* w13: 64-bit LCG random context (gRandom) and the g-state at gGameData+0xb0c. */

#pragma thumb on
void ScriptRace_SetLocalRacer(void *o, UnkMsg_0204d150 *m) {
    u8 v = m->fc->f0;
    (*(UnkG_w13 * *)&gGameData)->n = 1;
    (*(UnkG_w13 * *)&gGameData)->flags[0] = 0;
    (*(UnkG_w13 * *)&gGameData)->vals[0] = v;
}
#pragma thumb reset

/* w13: 64-bit LCG random context (gRandom) and the g-state at gGameData+0xb0c. */

#pragma thumb on
void ScriptRace_AddRacer(void *o, UnkMsg_0204d180 *m) {
    UnkArgs_0204d180 *a;
    u8 b;
    u32 c;
    s32 n;
    a = m->fc;
    b = a->f4;
    c = a->f8;
    n = (*(UnkG_w13 * *)&gGameData)->n;
    (*(UnkG_w13 * *)&gGameData)->flags[n] = a->f0;
    (*(UnkG_w13 * *)&gGameData)->extra[n] = b;
    (*(UnkG_w13 * *)&gGameData)->vals[n] = c;
    (*(UnkG_w13 * *)&gGameData)->n++;
#ifdef PLATFORM_DC
    LocalSession_OnRacerAdded();
#endif
}
#pragma thumb reset

/* w13: 64-bit LCG random context (gRandom) and the g-state at gGameData+0xb0c. */

#pragma thumb on
void ScriptRace_GetGrandPrixRaceCount(void *o, UnkMsg_0204d1c8 *m) {
    ScriptVariant t;
    t.value = (*(UnkG_w13 * *)&gGameData)->fadc;
    t.type = 2;
    ScriptVariant_Assign((u8 *)&m->f14, (u8 *)&t);
    ScriptVariant_dtor((s32)&t);
}
#pragma thumb reset

/* w13: 64-bit LCG random context (gRandom) and the g-state at gGameData+0xb0c. */

#pragma thumb on
void ScriptRace_GetGrandPrixRace(void *o, UnkMsg_0204d1f8 *m) {
    ScriptVariant t;
    t.value = (*(UnkG_w13 * *)&gGameData)->fae0;
    t.type = 2;
    ScriptVariant_Assign((u8 *)&m->f14, (u8 *)&t);
    ScriptVariant_dtor((s32)&t);
}

void ScriptRace_SetGrandPrixRaceCount(s32 p0, u8 *p1) {
    *(u32 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0xadc) = *(u32 *)*(u32 *)((u8 *)p1 + 0xc);
}

void ScriptRace_SetGrandPrixRace(s32 p0, u8 *p1) {
    *(u32 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0xae0) = *(u32 *)*(u32 *)((u8 *)p1 + 0xc);
}

static inline void VarInit_0204d254(ScriptVariant *t, u32 a, u8 b) {
    t->value = a;
    t->type = b;
    ScriptValue_AddRef(*(UnkVal_func_0206c1e8 *)&t->value, b);
}
void ScriptRace_SetGrandPrixTracks(void *o, UnkMsg_0204d254 *m) {
    s32 i;
    UnkSub_0204d254 *s;
    u32 x;
    ScriptVariant t;
    s32 y;
    s = &(*(UnkG_0204d254 * *)&gGameData)->sub;
    for (i = 0; i < s->n; i++) {
        VarInit_0204d254(&t, m->fc->f0, *m->f8);
        x = ScriptVariant_ToInt((const UnkVar_w15 *)ScriptArrayType_GetAt(((u8 *)&gScriptArrayType), (UnkTab_0206cf10 **)&t, *(s32 *)&y = i));
        ScriptVariant_dtor((s32)&t);
        s->arr[i] = x;
    }
}

void ScriptRace_GetGrandPrixTrack(void *o, UnkMsg_0204d2ac *m) {
    ScriptVariant t;
    t.value = (*(UnkG_0204d2ac * *)&gGameData)->arr[m->fc->f0];
    t.type = 2;
    ScriptVariant_Assign((u8 *)&m->f14, (u8 *)&t);
    ScriptVariant_dtor((s32)&t);
}

void ScriptRace_SetTrack(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)*(u32 *)((u8 *)p1 + 0xc);
    if (t0 != 0) {
        STD_CopyString(sTrackName, (const char *)t0);
        *(u32 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0xb84) = (u32)sTrackName;
        *(u32 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0xbd8) = *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x4);
    }
}

void ScriptRace_SetWfcMode(s32 p0, u8 *p1) {
    s32 v0 = 1;
    if (*(u32 *)*(u32 *)((u8 *)p1 + 0xc) == 0) {
        v0 = 0;
    }
    *(u8 *)((u8 *)*(u32 *)((u8 *)&gRaceResults) + 0x34c) = v0;
}

void ScriptRace_IsWfcMode(s32 p0, s32 p1) {
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), *(u8 *)((u8 *)*(u32 *)((u8 *)&gRaceResults) + 0x34c));
}

void ScriptRace_SetWfcFriendMode(s32 p0, u8 *p1) {
    s32 v0 = 1;
    if (*(u32 *)*(u32 *)((u8 *)p1 + 0xc) == 0) {
        v0 = 0;
    }
    *(u8 *)((u8 *)*(u32 *)((u8 *)&gRaceResults) + 0x34d) = v0;
}

void ScriptRace_IsWfcFriendMode(s32 p0, s32 p1) {
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), *(u8 *)((u8 *)*(u32 *)((u8 *)&gRaceResults) + 0x34d));
}

void ScriptRace_GetResult(void *self, UnkReq_0204d38c *req) {
    switch (req->args[0]) {
    case 0x8e5d4281:
#ifdef PLATFORM_DC
        {   /* the original had no computer racers in games of several people, and so no names for them */
            const char *name = LocalSession_ComputerName(req->mode == 1 ? 0 : (*(u32 **)((u8 *)req + 0xc))[1]);
            if (name != NULL) {
                ((void (*)(void *, s32))ScriptVariant_SetConstString)(req->ret, (s32)name);
                break;
            }
        }
#endif
        if (req->mode == 1) {
            ((void (*)(void *, s32))ScriptVariant_SetConstString)(req->ret, ((s32 (*)(void *, u32))ResultList_GetName)((void *)RaceResults_GetCurrent((s32)(*(void * *)&gRaceResults)), 0));
        } else {
            ((void (*)(void *, s32))ScriptVariant_SetConstString)(req->ret, ((s32 (*)(void *, u32))ResultList_GetName)((void *)RaceResults_GetCurrent((s32)(*(void * *)&gRaceResults)), (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0x8aa90522:
        if (req->mode == 1) {
            ((void (*)(void *, s32))ScriptVariant_SetInt)(req->ret, ResultList_GetCharacter((u8 *)RaceResults_GetCurrent((s32)(*(void * *)&gRaceResults)), 0));
        } else {
            ((void (*)(void *, s32))ScriptVariant_SetInt)(req->ret, ResultList_GetCharacter((u8 *)RaceResults_GetCurrent((s32)(*(void * *)&gRaceResults)), (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0xc49ee20a:
        if (req->mode == 1) {
            ((void (*)(void *, s32))ScriptVariant_SetUlong)(req->ret, ((s32 (*)(void *, u32))ResultList_GetWins)((void *)RaceResults_GetCurrent((s32)(*(void * *)&gRaceResults)), 0));
        } else {
            ((void (*)(void *, s32))ScriptVariant_SetUlong)(req->ret, ((s32 (*)(void *, u32))ResultList_GetWins)((void *)RaceResults_GetCurrent((s32)(*(void * *)&gRaceResults)), (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0x93c8d9dc:
        if (req->mode == 1) {
            ((void (*)(void *, s32))ScriptVariant_SetUlong)(req->ret, ((s32 (*)(void *, u32))ResultList_GetRank)((void *)RaceResults_GetCurrent((s32)(*(void * *)&gRaceResults)), 0));
        } else {
            ((void (*)(void *, s32))ScriptVariant_SetUlong)(req->ret, ((s32 (*)(void *, u32))ResultList_GetRank)((void *)RaceResults_GetCurrent((s32)(*(void * *)&gRaceResults)), (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0x26ed1e6a:
        if (req->mode == 1) {
            ((void (*)(void *, s32))ScriptVariant_SetUlong)(req->ret, RaceResults_GetStandingRank((s32)(*(void * *)&gRaceResults), 0));
        } else {
            ((void (*)(void *, s32))ScriptVariant_SetUlong)(req->ret, RaceResults_GetStandingRank((s32)(*(void * *)&gRaceResults), (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0x323e5b64:
        if (req->mode == 1) {
            ((void (*)(void *, s32))ScriptVariant_SetInt)(req->ret, RaceResults_GetStandingChange((s32)(*(void * *)&gRaceResults), 0));
        } else {
            ((void (*)(void *, s32))ScriptVariant_SetInt)(req->ret, RaceResults_GetStandingChange((s32)(*(void * *)&gRaceResults), (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0x561ffa61:
        if (req->mode == 1) {
            ((void (*)(void *, s32))ScriptVariant_SetUlong)(req->ret, ((s32 (*)(void *, u32))RaceResults_GetStandingWinRank)((*(void * *)&gRaceResults), 0));
        } else {
            ((void (*)(void *, s32))ScriptVariant_SetUlong)(req->ret, ((s32 (*)(void *, u32))RaceResults_GetStandingWinRank)((*(void * *)&gRaceResults), (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0xcf0756f6:
        if (req->mode == 1) {
            ((void (*)(void *, s32))ScriptVariant_SetUlong)(req->ret, ((s32 (*)(void *, u32))ResultList_GetPoints)((void *)RaceResults_GetCurrent((s32)(*(void * *)&gRaceResults)), 0));
        } else {
            ((void (*)(void *, s32))ScriptVariant_SetUlong)(req->ret, ((s32 (*)(void *, u32))ResultList_GetPoints)((void *)RaceResults_GetCurrent((s32)(*(void * *)&gRaceResults)), (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0xb71a94a8:
        if (req->mode == 1) {
            ((void (*)(void *, s32))ScriptVariant_SetUlong)(req->ret, RaceResults_GetStandingPoints((s32)(*(void * *)&gRaceResults), 0));
        } else {
            ((void (*)(void *, s32))ScriptVariant_SetUlong)(req->ret, RaceResults_GetStandingPoints((s32)(*(void * *)&gRaceResults), (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0xdd31df67:
        ((void (*)(void *, s32))ScriptVariant_SetUlong)(req->ret, ResultList_GetCount((u8 *)RaceResults_GetCurrent((s32)(*(void * *)&gRaceResults))));
        break;
    case 0x9c07b10a:
        ((void (*)(void *, s32))ScriptVariant_SetUlong)(req->ret, RaceResults_GetRaceIndex((s32)(*(void * *)&gRaceResults)));
        break;
    case 0xf00266cb:
        ((void (*)(void *, s32))ScriptVariant_SetUlong)(req->ret, RaceResults_GetCup((s32)(*(void * *)&gRaceResults)));
        break;
    case 0xaf27f4e7:
        ((void (*)(void *, s32))ScriptVariant_SetInt)(req->ret, *(s32 *)((u8 *)(*(void * *)&gRaceResults) + 0x334));
        break;
    case 0x90c07478:
        if (req->mode == 1) {
            ((void (*)(void *, s32))ScriptVariant_SetUlong)(req->ret, ((s32 (*)(void *, u32))ResultList_GetTime)((void *)RaceResults_GetCurrent((s32)(*(void * *)&gRaceResults)), 0));
        } else {
            ((void (*)(void *, s32))ScriptVariant_SetUlong)(req->ret, ((s32 (*)(void *, u32))ResultList_GetTime)((void *)RaceResults_GetCurrent((s32)(*(void * *)&gRaceResults)), (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0xef486420:
        ((void (*)(void *, s32))ScriptVariant_SetUlong)(req->ret, ((u32 (*)(void *))RaceResults_GetDistance)((*(void * *)&gRaceResults)) / 10);
        break;
    case 0x624e164f:
        ((void (*)(void *, s32))ScriptVariant_SetUlong)(req->ret, RaceResults_GetRivalsBeaten((s32)(*(void * *)&gRaceResults)));
        break;
    case 0x65a37152:
        ((void (*)(void *, s32))ScriptVariant_SetUlong)(req->ret, RaceResults_GetCupBonus((*(void * *)&gRaceResults)));
        break;
    case 0xd90810f4:
        ((void (*)(void *, s32))ScriptVariant_SetUlong)(req->ret, *(s32 *)((u8 *)(*(void * *)&gRaceResults) + 0x338));
        break;
    case 0x5016dac6:
        if (req->mode == 1) {
            ((void (*)(void *, s32))ScriptVariant_SetInt)(req->ret, ((s32 (*)(void *, u32))ResultList_IsFinished)((void *)RaceResults_GetCurrent((s32)(*(void * *)&gRaceResults)), 0));
        } else {
            ((void (*)(void *, s32))ScriptVariant_SetInt)(req->ret, ((s32 (*)(void *, u32))ResultList_IsFinished)((void *)RaceResults_GetCurrent((s32)(*(void * *)&gRaceResults)), (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0xda79e95a:
        ((void (*)(void *, s32))ScriptVariant_SetInt)(req->ret, (*(u8 * *)&gGameData)[0xbd1]);
        break;
    }
}

void ScriptRace_SetResult(void *o, UnkMsg_0204d79c *m) {
    UnkArgs_0204d79c *a = m->fc;
    switch (a->f0) {
    case 0xcf0756f6:
        ResultList_SetPoints((u8 *)RaceResults_GetCurrent((s32)gRaceResults), a->f4, a->f8);
        break;
    case 0xf7d08bd9:
        RaceResults_Reset((UnkStruct_02020020 *)gRaceResults);
        break;
    case 0x37e32d60:
        RaceResults_NextRace((UnkStruct_0202069c_RaceResults_NextRace *)gRaceResults);
        break;
    case 0xf00266cb:
        RaceResults_SetCup((s32)gRaceResults, a->f4);
        break;
    case 0xd90810f4:
        gRaceResults->raceCount = a->f4;
        break;
    case 0xaf27f4e7:
        gRaceResults->grandPrixDifficulty = a->f4;
        break;
    }
}

void ScriptRace_GetMissionResult(void *self, UnkReq_0204d834 *req) {
    switch (req->args[0]) {
    case 0x49225ffd:
        ScriptVariant_SetInt(req->ret, MissionResult_GetMissionId((u8 *)gMissionResult));
        break;
    case 0x18da9315:
        ScriptVariant_SetInt(req->ret, MissionResult_GetDistance((u8 *)gMissionResult));
        break;
    case 0x8d20a970:
        ScriptVariant_SetInt(req->ret, MissionResult_GetStars((u8 *)gMissionResult));
        break;
    case 0xecafa01f:
        ScriptVariant_SetInt(req->ret, MissionResult_GetCharacter((u8 *)gMissionResult));
        break;
    case 0x668ad35e:
        if (MissionResult_HasFailed((u8 *)gMissionResult)) {
            ScriptVariant_SetInt(req->ret, 0);
        } else {
            ScriptVariant_SetInt(req->ret, 1);
        }
        break;
    case 0x132c557f:
        ScriptVariant_SetUlong(req->ret, 0x14);
        break;
    case 0xfd270921:
        ScriptVariant_SetInt(req->ret, MissionResult_WasQuit((u8 *)gMissionResult));
        break;
    }
}

void ScriptRace_LoadMission(void) {
    ParamFile t;
    ParamFile *p = (ParamFile *)FrontEndParams_GetMissionFile((s32)gFrontEndParams);
    t.data = p->data;
    t.numTables = p->numTables;
    t.tables = p->tables;
    t.fxType = p->fxType;
    t.stringType = p->stringType;
    t.intType = p->intType;
    t.uintType = p->uintType;
    RaceSetup_LoadMission(&t);
}

void ScriptRace_GetLocalRacerPoints(s32 p0, s32 p1) {
    s32 t0 = RaceResults_GetCurrent(*(u32 *)((u8 *)&gRaceResults));
    s32 t1 = ResultList_GetCount((u8 *)t0);
#ifdef PLATFORM_DC
    s32 t2 = ResultList_GetRank((u8 *)t0, LocalSession_BestHuman());
#else
    s32 t2 = ResultList_GetRank((u8 *)t0, 0);
#endif
    s32 t3 = RaceResults_GetPointsForRank(t1, t2);
    ScriptVariant_SetUlong(((u8 *)p1 + 0x14), t3);
}

void ScriptRace_GetPointsForRank(void *self, UnkStruct_0204d98c *c)
{
    ScriptVariant_SetUlong(c->out, RaceResults_GetPointsForRank(c->args->value, c->args->type));
}

void ScriptRace_GetTrackName(s32 p0, s32 p1) {
    s32 t0 = ((s32 (*)())VMRefString_Create)(*(u32 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0xb84), *(u32 *)((u8 *)&gGameData));
    ScriptVariant_SetRefString(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset

