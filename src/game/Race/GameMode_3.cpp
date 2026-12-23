// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Race/GameMode.h"
#include "engine/Audio/AudioUtil.h"
#include "engine/Audio/STAudio.h"
#include "engine/Core/DebugMenu.h"
#include "engine/Core/NameHash.h"
#include "engine/Math/Vector.h"
#include "game/Entities/EntityManager.h"
#include "game/HUD/Hud.h"
#include "game/HUD/HudWinStars.h"
#include "game/Main/MainLoop.h"
#include "game/Menu/ScriptRace.h"
#include "game/Mission/MissionEndMessages.h"
#include "game/Mission/MissionResult.h"
#include "game/Race/Race.h"
#include "game/Race/RacerCounters.h"
#include "game/Racer/Racer.h"
#include "game/Track/Track.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_vec.h"

typedef struct List_02021eec List_02021eec;
typedef struct List_02022344 List_02022344;
typedef struct Player_02021eec Player_02021eec;
typedef struct UnkEnt_02021b98 UnkEnt_02021b98;
typedef struct UnkEnt_02021ddc UnkEnt_02021ddc;
typedef struct UnkInfo_02022270 UnkInfo_02022270;
typedef struct UnkList_02021ddc UnkList_02021ddc;
typedef struct UnkList_02022144 UnkList_02022144;
typedef struct UnkNode_02021ddc UnkNode_02021ddc;
typedef struct UnkNode_02022144 UnkNode_02022144;
typedef struct UnkObjHead_02021ddc UnkObjHead_02021ddc;
typedef struct UnkObj_02021150 UnkObj_02021150;
typedef struct UnkStruct_02030c44_Race_SetState UnkStruct_02030c44_Race_SetState;
typedef struct UnkTable_02022270 UnkTable_02022270;

struct UnkObj_02021150 {
    u8 pad0[0x64];
    s32 f64;
};

struct List_02022344 {
    s32 n;
};

struct UnkInfo_02022270 {
    u8 pad0[0x1a];
    u16 pad1a_lo : 13;
    u16 type : 3;
    u8 pad1c[4];
};

struct UnkTable_02022270 {
    UnkInfo_02022270 *base;
};

struct UnkNode_02021ddc {
    u8 pad0[0x1a];
    u16 f1a_lo : 13;
    u16 f1a : 3;
    u8 pad1c[4];
};

struct UnkList_02021ddc {
    UnkNode_02021ddc *nodes;
};

struct UnkEnt_02021ddc {
    u8 pad0[0x50];
    s32 f50;
    u8 pad54[0x60 - 0x54];
    s32 f60;
};

struct UnkObjHead_02021ddc {
    u8 pad0[0xc];
    s32 fc;
    u8 pad10[4];
    UnkEnt_02021ddc *f14[1];
};

struct Player_02021eec {
    u8 pad0[0x50];
    s32 f50;
    u8 pad54[0x60 - 0x54];
    s32 f60;
};

struct List_02021eec {
    s32 n;
    u8 pad4[4];
    Player_02021eec *tab[1];
};

struct UnkNode_02022144 {
    u8 pad0[0x1a];
    u16 f1a_lo : 13;
    u16 f1a : 3;
    s32 f1c;
};

struct UnkList_02022144 {
    UnkNode_02022144 *nodes;
};

struct UnkEnt_02021b98 {
    u8 pad0[0x64];
    s32 f64;
};

/* Object list used by GateList_Reset..func_02021xxx. */

#pragma thumb on

s32 GateList_FindTouched(GateList *p, void *arg) {
    s32 i;
    for (i = 0; i < p->count; i++) {
        if (p->passed[i] == 0 && GateList_IsTouching(p, (UnkObj_02020fd0 *)arg, (UnkObj_02020fd0 *)p->items[i])) {
            return i;
        }
    }
    return -1;
}

#pragma thumb reset

static inline fx32 FxMul_02020fd0(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline void Up_02020fd0(const Mtx_02020fd0 *m, s32 *out, fx32 s)
{
    const VecFx32 *r = (const VecFx32 *)((u32)m->m[1]);
    fx32 z = FxMul_02020fd0(r->z, s);
    fx32 y = FxMul_02020fd0(r->y, s);
    fx32 x = FxMul_02020fd0(r->x, s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Add_02020fd0(s32 *out, const VecFx32 *a, const VecFx32 *b)
{
    fx32 z = a->z + b->z;
    fx32 y = a->y + b->y;
    fx32 x = a->x + b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Sub_02020fd0(s32 *out, const VecFx32 *a, const VecFx32 *b)
{
    fx32 z = a->z - b->z;
    fx32 y = a->y - b->y;
    fx32 x = a->x - b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

#pragma thumb on

BOOL GateList_IsTouching(void *unused, UnkObj_02020fd0 *b, UnkObj_02020fd0 *a)
{
    VecFx32 posA;
    VecFx32 posB;
    VecFx32 velA;
    VecFx32 velB;
    VecFx32 d;
    fx32 sa;
    fx32 sb;

    sa = FX_Mul(0x38000, a->f34);
    Up_02020fd0(&a->mtx, (s32 *)&velA, sa);
    Add_02020fd0((s32 *)&posA, &a->pos, &velA);
    sb = (*(CharacterInfo *)((u32)&kCharacters[b->type])).bodyRadius;
    Up_02020fd0(&b->mtx, (s32 *)&velB, sb);
    Add_02020fd0((s32 *)&posB, &b->pos, &velB);
    Sub_02020fd0((s32 *)&d, &posB, (VecFx32 *)((u32)&b->base));
    return Segment_IntersectsSphere(&posA, sa, &d, &posB, sb);
}

void GateList_SetPassed(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x4) = (*(u32 *)((u8 *)p0 + 0x4) + 0x1);
    *(u8 *)((u8 *)((s32)p0 + (s32)p1) + 0x198) = 1;
    *(u8 *)((u8 *)*(u32 *)((u8 *)*(u32 *)((u8 *)((s32)p0 + ((s32)p1 << 2)) + 0x8) + 0x40) + 0x4) = 0;
}

#pragma thumb reset

/* Object list used by GateList_Reset..func_02021xxx. */

#pragma thumb on

s32 GateList_Update(GateList *p, void *arg) {
    s32 idx = GateList_FindTouched(p, arg);
    if (idx != -1) {
        s32 n = ((UnkObj_02021150 *)p->items[idx])->f64;
        s32 t;
        if (n > 0) {
            STAudio_Play((const char *)0x9dcfa1d2, 0, 0);
        } else {
            STAudio_Play((const char *)0x330c48b6, 0, 0);
        }
        t = Race_GetTimer((s32)gRace);
        t += n * 60;
        if (t < 1) {
            t = 1;
        }
        Race_SetTimer((s32)gRace, t, 1);
        GateList_SetPassed((u8 *)p, idx);
    }
    return idx;
}

s32 MissionMode_ctor(u8 *p0) {
    *(u32 *)p0 = (u32)MissionMode_vtable;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0x208) = 0;
    *(u8 *)((u8 *)p0 + 0x210) = 0;
    *(u32 *)((u8 *)p0 + 0x20c) = 0;
    *(u8 *)((u8 *)p0 + 0x211) = 0;
    *(u8 *)((u8 *)p0 + 0x212) = 0;
    return (s32)p0;
}

#pragma thumb reset

/* Object list used by GateList_Reset..func_02021xxx. */

#pragma thumb on

void MissionMode_Init(MissionMode *p) {
    u8 *o;
    p->localRacer = Race_GetLocalRacer(gRace);
    p->resetScoreOnTimeOut = 1;
    p->isTouchingWall = 0;
    p->driftScore = 0;
    p->crashPenaltyTotal = 0;
    ((void (*)(void *, void *, const char *, const char *, s32, s32))DebugMenu_AddFixed)((void *)gDebugMenu, ((u8 *)&sCrashPenalty), data_02105cec, data_02105cf8, 1, 0);
    p->base.previousTimer = *(u32 *)((*(u8 * *)&gGameData) + 0xb20);
    if ((*(u8 * *)&gGameData)[0xbd4] != 0) {
        Racer_SetUnlimitedPickup((s32)p->localRacer, *(u32 *)((*(u8 * *)&gGameData) + 0xb94));
    }
    STAudio_LoadXml(data_02105d00);
    o = (*(u8 * *)&gGameData) + 0xacc;
    if (o != NULL) {
        char buf[32];
        AudioUtil_SNPrintf(buf, 0x1f, data_02105d0c, *(u32 *)(o + 0xb8));
        STAudio_LoadXml(buf);
    }
    GateList_Reset(&p->gates);
    MissionMode_UpdateStars((UnkStruct_020215d0 *)p, 0);
}

static inline NameHash GetHash_02021298(void) {
    if (!(sMissionEndMarkerTypeHashGuard & 1)) {
        sMissionEndMarkerTypeHash.hash = NameHash_FromString(&sMissionEndMarkerTypeHash, (const s8 *)data_021046f8);
        sMissionEndMarkerTypeHashGuard |= 1;
    }
    return sMissionEndMarkerTypeHash;
}

void MissionMode_Start(void) {
    u8 *r;
    NameHash h = GetHash_02021298();
    r = ((u8 * (*)(void *, NameHash))EntityManager_FindFirstByType)(data_027e0060, h);
    if (r != NULL) {
        *(u32 *)((*(u8 * *)&gGameData) + 0xbe4) = *(u32 *)(r + 0x68);
    }
}

struct UnkStruct_020212ec {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    u32 f4;
    u8 *f8;
};

extern "C" {

void MissionMode_Update(UnkStruct_020212ec *p) {
    if (p->f8[0xacc] != 0) {
        p->v31();
        MissionMode_StoreResult((UnkStruct_0202156c *)p);
        Race_SetState((UnkStruct_02030c44_Race_SetState *)(*(u8 * *)&gRace), 3);
        ((void (*)(void *))Hud_HideOverlays)(*(void **)((*(u8 * *)&gRace) + 0x4c));
    }
    p->v30();
}

}

void MissionMode_DrawDebugText(s32 p0) {
    ((s32 (*)(...))MissionMode_unk_02021678)(p0, -32, 7);
    ((s32 (*)(...))MissionMode_DrawDebugTimer)(p0, -32, 8);
}

void MissionMode_UpdateFinished(u8 *p0) {
    ((s32 (*)(...))*(u32 *)(*(u32 *)p0 + 0x80))(p0, *(u32 *)(*(u32 *)p0 + 0x80));
}

static inline void ResetA_02021354(void) {
    s32 i;
    for (i = 0; i < *(s32 *)((*(u8 * *)&gRace) + 0x774); i++) {
        u8 *obj = (u8 *)gRacers[i];
        if (obj[0xacc] == 0) {
            Racer_FinishRace((Racer *)obj, 0, 1);
        }
    }
}

static inline void ResetB_02021354(void) {
    u8 *obj;
    s32 i;
    for (i = 0; i < *(s32 *)((*(u8 * *)&gRace) + 0x774); i++) {
        obj = (u8 *)gRacers[i];
        if (obj[0xacc] == 0) {
            Racer_FinishRace((Racer *)obj, 0, 0);
            obj[0xace] = 1;
        }
    }
}

void MissionMode_OnTimeOut(void) {
    ResetA_02021354();
    ResetB_02021354();
    STAudio_Play((const char *)0xc1489c3f, 0, 0);
}

void MissionMode_FinishAllRacers(void) {
    s32 i;
    for (i = 0; i < *(s32 *)((*(u8 * *)&gRace) + 0x774); i++) {
        u8 *obj = (u8 *)gRacers[i];
        if (obj[0xacc] == 0) {
            Racer_FinishRace((Racer *)obj, 0, 0);
        }
    }
}

s32 MissionMode_UpdateCrashPenalty(UnkStruct_02021420 *p) {
    if (p->f210) {
        if (p->f8[0x904] == 0) {
            p->f210 = 0;
        }
    } else if (p->f8[0x904] != 0) {
        s32 d = VEC_DotProduct((const VecFx32 *)(p->f8 + 0x12c), (const VecFx32 *)(p->f8 + 0xa60));
        if (d < 0) {
            d = -d;
        }
        d = FX_Mul(d, sCrashPenalty) >> 12;
        p->f210 = 1;
        p->f208 += d;
        return d;
    }
    return 0;
}

s32 MissionMode_GetStarsForScore(void *unused, s32 v) {
    s32 i;
    u8 *t = (*(u8 * *)&gGameData) + 0xacc;
    i = 9;
    do {
        if (v >= *(s32 *)(t + i * 4 + 0xd0)) {
            return i + 1;
        }
        i--;
    } while (i >= 0);
    return 0;
}

void MissionMode_ShowTimeOutMessage(u8 *p0) {
    if (*(u8 *)(*(u8 **)(p0 + 0x8) + 0xacc) != 0) {
        if (Race_GetTimer((s32)gRace) == 0) {
            ((void (*)(void *))MissionEndMessages_ShowTimeUp)(gRace->endMessages);
        }
    }
}

u8 *MissionMode_FindRacerByPosition(void *unused, s32 id) {
    s32 i = 0;
    s32 n = *(s32 *)((*(u8 * *)&gRace) + 0x774);
    u8 *obj;
    while (i < n) {
        obj = (u8 *)gRacers[i];
        if (id == *(s32 *)(obj + 0xb58)) {
            return obj;
        }
        i++;
    }
    return (u8 *)NULL;
}

void MissionMode_ResetScore(u8 *p0) {
    RacerCounters_Set((UnkStruct_020208e0 *)(*(u32 *)((u8 *)p0 + 0x8) + 0x7b4), 0, 0, 1);
    RacerCounters_Set((UnkStruct_020208e0 *)(*(u32 *)((u8 *)p0 + 0x8) + 0x7b4), 6, 0, 1);
    RacerCounters_Set((UnkStruct_020208e0 *)(*(u32 *)((u8 *)p0 + 0x8) + 0x7b4), 0xa, 0, 1);
}

void MissionMode_SetFailed(s32 p0) {
    *(u8 *)((u8 *)p0 + 0x212) = 1;
    ((s32 (*)(...))MissionResult_SetFailed)(*(u32 *)((u8 *)&gMissionResult), 1, 0x212);
}

void MissionMode_StoreResult(UnkStruct_0202156c *p) {
    u32 v = *(u32 *)(p->f8 + 0x7e0);
    MissionResult_SetMissionId((u8 *)gMissionResult, *(u32 *)((*(u8 * *)&gGameData) + 0xb98));
    MissionResult_SetCharacter((u8 *)gMissionResult, *(u32 *)(p->f8 + 0x83c));
    MissionResult_SetDistance((u8 *)gMissionResult, *(s32 *)(p->f8 + 0x7b8) >> 12);
    MissionResult_SetStars((u8 *)gMissionResult, v);
    MissionResult_SetWasQuit((u8 *)gMissionResult, 0);
    MissionResult_SetFailed((u8 *)gMissionResult, p->f212);
}

void MissionMode_UpdateStars(UnkStruct_020215d0 *p, u8 flag) {
    s32 lvl;
    s32 cur;
    BOOL first;
    cur = *(s32 *)(p->f8 + 0x7e0);
    lvl = MissionMode_GetStarsForScore(p, *(s32 *)(p->f8 + 0x7d0));
    first = FALSE;
    if (lvl == 0) {
        first = TRUE;
        lvl++;
        flag = FALSE;
    }
    if (lvl > cur && flag) {
        HudWinStars_StartBigBurst((s32)gHudWinStars, 8);
    }
    if (lvl != cur) {
        RacerCounters_Set((UnkStruct_020208e0 *)(p->f8 + 0x7b4), 10, lvl, 1);
        if (!first) {
            if (lvl > cur) {
                STAudio_PlayNext((const char *)0x0dc660dd, 0);
            } else if (lvl < cur) {
                s32 tmp = 0x800;
                ((void (*)(u32, s32 *))STAudio_SetFreqOffset)(0x919ec5a3, &tmp);
                STAudio_PlayNext((const char *)0x919ec5a3, 0);
            }
        }
    }
}

void MissionMode_DrawDebugTimer(void) {
    Race_GetTimer(*(u32 *)((u8 *)&gRace));
}

void MissionMode_unk_02021674(void) {
}

void MissionMode_unk_02021678(void) {
}

void MissionMode_unk_0202167c(void) {
}

void MissionMode_FinaliseScore(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)&gGameData);
    if (*(u32 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0xb20) != 0) {
        s32 t1 = ((s32 (*)(...))Race_GetTimer)(*(u32 *)((u8 *)&gRace), t0);
        if (t1 == 0) {
            if (*(u8 *)((u8 *)p0 + 0x211) != 0) {
                MissionMode_ResetScore((u8 *)p0);
            }
        }
    }
}

void MissionMode_DrawFinishedDebugText(s32 p0) {
    ((s32 (*)(...))MissionMode_unk_02021678)(p0, 3, 0xa);
    ((s32 (*)(...))MissionMode_DrawDebugTimer)(p0, 3, 0xc);
}

void MissionMode_OnQuit(s32 p0) {
    MissionMode_ResetScore((u8 *)p0);
    MissionMode_StoreResult((UnkStruct_0202156c *)p0);
    MissionResult_SetWasQuit((u8 *)*(u32 *)((u8 *)&gMissionResult), 1);
}

static inline void BaseInit_020216f4(UnkStruct_020216f4 *p) {
    p->vt = MissionMode_vtable;
    p->f8 = 0;
    p->f208 = 0;
    p->f210 = 0;
    p->f20c = 0;
    p->f211 = 0;
    p->f212 = 0;
}

UnkStruct_020216f4 *MissionRaceMode_ctor(UnkStruct_020216f4 *p) {
    BaseInit_020216f4(p);
    p->vt = MissionRaceMode_vtable;
    return p;
}

void MissionRaceMode_Init(s32 p0) {
    MissionMode_Init((MissionMode *)p0);
    Hud_AddMissionElements((void *)*(u32 *)((u8 *)*(u32 *)((u8 *)&gRace) + 0x4c), 2);
}

struct UnkObj_0202173c {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    u8 *f4;
    u8 *f8;
};

extern "C" {

void MissionRaceMode_Update(UnkObj_0202173c *o)
{
    s32 i;
    u8 *g;
    s32 n;

    Race_CountStillRacing((Race *)(*(u8 * *)&gRace));
    g = (*(u8 * *)&gRace);
    n = *(s32 *)(g + 0x774);
    for (i = 0; i < n; i++) {
        if (((u8 * *)gRacers)[i][0xacc] != 0) {
            if (g[0x785] == 0 && o->f8[0xacc] == 0) {
                Race_SetTimer((s32)g, 0x708, 0);
            }
            (*(u8 * *)&gRace)[0x785] = 1;
            break;
        }
    }
    if (o->f8[0xacc] != 0) {
        o->v31();
        MissionMode_StoreResult((UnkStruct_0202156c *)o);
        Race_SetState((UnkStruct_02030c44_Race_SetState *)(*(u8 * *)&gRace), 3);
        ((void (*)(void *))Hud_HideOverlays)(*(void **)((*(u8 * *)&gRace) + 0x4c));
    }
    o->v30();
    if (o->f8[0xacc] != 0) {
        if (o->f8[0xace] == 0) {
            MissionEndMessages_PlayResult((s32 *)*(void **)((*(u8 * *)&gRace) + 0x5c), (s32)o->f8, 1);
            MissionEndMessages_ShowPlace(*(void **)((*(u8 * *)&gRace) + 0x5c), *(s32 *)(o->f8 + 0xb58));
        } else {
            MissionEndMessages_PlayResult((s32 *)*(void **)((*(u8 * *)&gRace) + 0x5c), (s32)o->f8, 0);
            MissionMode_SetFailed((s32)o);
            MissionMode_ShowTimeOutMessage((u8 *)o);
        }
    }
}

}

struct UnkStruct_02021814 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32();
    u32 f4;
    u8 *f8;
};

extern "C" {

void MissionRaceMode_UpdateFinished(UnkStruct_02021814 *p) {
    s32 r = Race_CountStillRacing((Race *)(*(u8 * *)&gRace));
    if (p->f8[0xacc] != 0) {
        r = 0;
    }
    MissionEndMessages_Update((MissionEndMessages *)*(void **)((*(u8 * *)&gRace) + 0x5c), r != 0);
    p->v32();
}

}

void MissionRaceMode_DrawDebugText(s32 p0) {
    ((s32 (*)(...))MissionMode_unk_02021678)(p0, -32, 7);
    ((s32 (*)(...))MissionMode_unk_0202167c)(p0, -32, 8);
    ((s32 (*)(...))MissionMode_unk_02021674)(p0, -32, 9);
}

void MissionRaceMode_FinaliseScore(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    s32 t1 = *(u8 *)((u8 *)*(u32 *)((u8 *)p0 + 0x8) + 0xace);
    if (t1 != 0) {
        ((s32 (*)(...))MissionMode_ResetScore)(p0, t1, 0xace, t0);
        return;
    }
    RacerCounters_Set((UnkStruct_020208e0 *)(t0 + 0x7b4), 6, (0xb - *(u32 *)((u8 *)t0 + 0xb58)), 1);
    MissionMode_UpdateStars((UnkStruct_020215d0 *)p0, 0);
}

void MissionRaceMode_DrawFinishedDebugText(s32 p0) {
    ((s32 (*)(...))MissionMode_unk_02021674)(p0, 0xd, 7);
}

static inline void BaseInit_020218c4(UnkStruct_020218c4 *p) {
    p->vt = MissionMode_vtable;
    p->f8 = 0;
    p->f208 = 0;
    p->f210 = 0;
    p->f20c = 0;
    p->f211 = 0;
    p->f212 = 0;
}

UnkStruct_020218c4 *MissionEliminatorMode_ctor(UnkStruct_020218c4 *p) {
    BaseInit_020218c4(p);
    p->vt = MissionEliminatorMode_vtable;
    return p;
}

void MissionEliminatorMode_Init(s32 p0) {
    MissionMode_Init((MissionMode *)p0);
    Hud_AddMissionElements((void *)*(u32 *)((u8 *)*(u32 *)((u8 *)&gRace) + 0x4c), 3);
    Race_SetTimer(*(u32 *)((u8 *)&gRace), *(u32 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0xb20), 1);
    *(u32 *)((u8 *)p0 + 0x214) = 0;
}

struct UnkObj_0202192c {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    u8 *f4;
    u8 *f8;
    u8 padc[0x214 - 0xc];
    s32 f214;
};

extern "C" {

void MissionEliminatorMode_Update(UnkObj_0202192c *o)
{
    s32 r = 0;

    if (o->f8[0xacc] == 0) {
        r = Race_CountStillRacing((Race *)(*(u8 * *)&gRace));
    }
    if (*(s32 *)(o->f8 + 0xb58) == 1) {
        o->f214++;
    }
    if (r <= 1) {
        ((void (*)(UnkObj_0202192c *))MissionMode_FinishAllRacers)(o);
    }
    if (o->f8[0xacc] != 0) {
        o->v31();
        MissionMode_StoreResult((UnkStruct_0202156c *)o);
        Race_SetState((UnkStruct_02030c44_Race_SetState *)(*(u8 * *)&gRace), 3);
        ((void (*)(void *))Hud_HideOverlays)(*(void **)((*(u8 * *)&gRace) + 0x4c));
    }
    o->v30();
    if (o->f8[0xacc] != 0) {
        if (*(s32 *)(o->f8 + 0xb58) < *(s32 *)((*(u8 * *)&gRace) + 0x774)) {
            MissionEndMessages_PlayResult((s32 *)*(void **)((*(u8 * *)&gRace) + 0x5c), (s32)o->f8, 1);
        } else {
            MissionEndMessages_PlayResult((s32 *)*(void **)((*(u8 * *)&gRace) + 0x5c), (s32)o->f8, 0);
            MissionMode_SetFailed((s32)o);
        }
        MissionEndMessages_ShowPlace(*(void **)((*(u8 * *)&gRace) + 0x5c), *(s32 *)(o->f8 + 0xb58));
    } else if (r == *(s32 *)(o->f8 + 0xb58)) {
        o->v27();
    }
    o->v30();
}

}

struct UnkStruct_02021a04 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32();
};

extern "C" {

void MissionEliminatorMode_UpdateFinished(UnkStruct_02021a04 *p) {
    MissionEndMessages_Update((MissionEndMessages *)*(void **)((*(u8 * *)&gRace) + 0x5c), FALSE);
    p->v32();
}

}

void MissionEliminatorMode_FinaliseScore(u8 *p0) {
    RacerCounters_Set((UnkStruct_020208e0 *)(*(u32 *)((u8 *)p0 + 0x8) + 0x7b4), 6, (0xb - *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x8) + 0xb58)), 1);
    MissionMode_UpdateStars((UnkStruct_020215d0 *)p0, 0);
}

void MissionEliminatorMode_DrawDebugText(s32 p0) {
    ((s32 (*)(...))MissionMode_DrawDebugTimer)(p0, -32, 7);
}

void MissionEliminatorMode_DrawFinishedDebugText(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x78))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x78));
}

void MissionEliminatorMode_OnTimeOut(UnkStruct_02021a6c *p) {
    s32 n = Race_CountStillRacing((Race *)(*(u8 * *)&gRace));
    u8 *obj = MissionMode_FindRacerByPosition(p, n);
    Racer_FinishRace((Racer *)obj, 1, 0);
    obj[0x810] = 0;
    if (obj != p->f8) {
        obj[0xace] = 1;
        obj[0x7e8] = 0;
    }
    if (obj == p->f8) {
        STAudio_Play((const char *)0xc1489c3f, 0, 0);
    } else {
        s32 tmp = 0x1000;
        ((void (*)(u32, s32 *))STAudio_SetFreqOffset)(0x919ec5a3, &tmp);
        STAudio_Play((const char *)0x919ec5a3, 0, 0);
        if (n > 2) {
            Hud_QueueNameMessage((s32)*(void **)((*(u8 * *)&gRace) + 0x4c), 0xe35153f9, *(u32 *)(obj + 0x83c), 60);
        }
    }
    if (p->f8[0xacc] == 0) {
        Race_SetTimer((s32)(*(u8 * *)&gRace), *(u32 *)((*(u8 * *)&gGameData) + 0xb20), 1);
    }
}

static inline void BaseInit_02021b24(UnkStruct_02021b24 *p) {
    p->vt = MissionMode_vtable;
    p->f8 = 0;
    p->f208 = 0;
    p->f210 = 0;
    p->f20c = 0;
    p->f211 = 0;
    p->f212 = 0;
}

UnkStruct_02021b24 *MissionTimedGatesMode_ctor(UnkStruct_02021b24 *p) {
    BaseInit_02021b24(p);
    p->vt = MissionTimedGatesMode_vtable;
    return p;
}

void MissionTimedGatesMode_Init(s32 p0) {
    MissionMode_Init((MissionMode *)p0);
    *(u32 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0xb10) = 1;
    Hud_AddMissionElements((void *)*(u32 *)((u8 *)*(u32 *)((u8 *)&gRace) + 0x4c), 4);
    Race_SetTimer(*(u32 *)((u8 *)&gRace), *(u32 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0xb20), 1);
    *(u8 *)((u8 *)p0 + 0x211) = 1;
}

struct UnkObj_02021b98 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    u8 *f4;
    u8 *f8;
    u8 fc[8];
    UnkEnt_02021b98 *f14[4];
};

extern "C" {

void MissionTimedGatesMode_Update(UnkObj_02021b98 *o)
{
    if (o->f8[0xacc] == 0) {
        s32 k = ((s32 (*)(void *, void *))GateList_Update)(&o->fc, o->f8);
        if (k != -1) {
            if (o->f14[k]->f64 > 0) {
                ((void (*)(u8 *, s32, s32))RacerCounters_Add)(o->f8 + 0x7b4, 6, 10);
                ((void (*)(void *))Hud_ShowGateScored)(*(void **)((*(u8 * *)&gRace) + 0x4c));
            } else {
                ((void (*)(u8 *, s32, s32))RacerCounters_Add)(o->f8 + 0x7b4, 6, -5);
            }
            HudWinStars_StartStream((s32)(*(void * *)&gHudWinStars), 10, 2);
        }
    }
    MissionMode_UpdateCrashPenalty((UnkStruct_02021420 *)o);
    MissionMode_UpdateStars((UnkStruct_020215d0 *)o, 1);
    if (o->f8[0xacc] != 0) {
        o->v31();
        MissionMode_StoreResult((UnkStruct_0202156c *)o);
        ((void (*)(u8 *, s32))Race_SetState)((*(u8 * *)&gRace), 3);
        ((void (*)(void *))Hud_HideOverlays)(*(void **)((*(u8 * *)&gRace) + 0x4c));
    }
    o->v30();
    if (o->f8[0xacc] != 0) {
        if (Race_GetTimer((s32)(*(u8 * *)&gRace))) {
            MissionEndMessages_PlayResult((s32 *)*(void **)((*(u8 * *)&gRace) + 0x5c), (s32)o->f8, 1);
            ((void (*)(void *))MissionEndMessages_ShowFinish)(*(void **)((*(u8 * *)&gRace) + 0x5c));
        } else {
            MissionEndMessages_PlayResult((s32 *)*(void **)((*(u8 * *)&gRace) + 0x5c), (s32)o->f8, 0);
            MissionMode_SetFailed((s32)o);
            MissionMode_ShowTimeOutMessage((u8 *)o);
        }
    }
    o->v27();
}

}

struct UnkStruct_02021c90 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32();
};

extern "C" {

void MissionTimedGatesMode_UpdateFinished(UnkStruct_02021c90 *p) {
    MissionEndMessages_Update((MissionEndMessages *)*(void **)((*(u8 * *)&gRace) + 0x5c), FALSE);
    p->v32();
}

}

void MissionTimedGatesMode_DrawDebugText(s32 p0) {
    ((s32 (*)(...))MissionMode_DrawDebugTimer)(p0, -32, 8);
}

void MissionTimedGatesMode_FinaliseScore(void) {
}

void MissionTimedGatesMode_DrawFinishedDebugText(void) {
    Race_GetTimer(*(u32 *)((u8 *)&gRace));
}

void MissionTimedGatesMode_OnTimeOut(UnkStruct_02021cd4 *p) {
    STAudio_Play((const char *)0xc1489c3f, 0, 0);
    ((void (*)(UnkStruct_02021cd4 *))MissionMode_FinishAllRacers)(p);
    RacerCounters_Set((UnkStruct_020208e0 *)(p->f8 + 0x7b4), 6, 0, 1);
}

static inline void BaseInit_02021d04(UnkStruct_02021d04 *p) {
    p->vt = MissionMode_vtable;
    p->f8 = 0;
    p->f208 = 0;
    p->f210 = 0;
    p->f20c = 0;
    p->f211 = 0;
    p->f212 = 0;
}

UnkStruct_02021d04 *MissionGatesMode_ctor(UnkStruct_02021d04 *p) {
    BaseInit_02021d04(p);
    p->vt = MissionGatesMode_vtable;
    return p;
}

static inline u32 Rand_02021d34(u32 max) {
    gRandom.x = gRandom.mul * gRandom.x + gRandom.add;
    return (u32)(((gRandom.x >> 32) * max) >> 32);
}

void MissionGatesMode_Init(MissionGatesMode *p) {
    MissionMode_Init((MissionMode *)p);
    *(u32 *)((*(u8 * *)&gGameData) + 0xb10) = 1;
    Hud_AddMissionElements(*(void **)((*(u8 * *)&gRace) + 0x4c), 5);
    Race_SetTimer((s32)(*(u8 * *)&gRace), *(u32 *)((*(u8 * *)&gGameData) + 0xb20), 1);
    p->correctGateCount = 0;
    p->objective = 0;
    p->nextGate = 0;
    p->base.resetScoreOnTimeOut = 1;
    p->unk_228 = 0;
    p->randomMul = Rand_02021d34(256);
    p->randomAdd = Rand_02021d34(256);
}

static inline NameHash GetHash_02021ddc(void) {
    if (!(sMissionEndMarkerTypeHashGuard & 1)) {
        sMissionEndMarkerTypeHash.hash = NameHash_FromString(&sMissionEndMarkerTypeHash, (const s8 *)data_021046f8);
        sMissionEndMarkerTypeHashGuard |= 1;
    }
    return sMissionEndMarkerTypeHash;
}

static inline void Init_02021ddc(void) {
    u8 *r;
    NameHash h = GetHash_02021ddc();
    r = ((u8 * (*)(void *, NameHash))EntityManager_FindFirstByType)(data_027e0060, h);
    if (r != NULL) {
        *(u32 *)((*(u8 * *)&gGameData) + 0xbe4) = *(u32 *)(r + 0x68);
    }
}

#define NODES_02021ddc(g) ((*(UnkList_02021ddc **)((g) + 0x2658))->nodes)

void MissionGatesMode_Start(u8 *o) {
    s32 i;
    UnkEnt_02021ddc *ent;
    u8 *g;
    s32 n;
    u32 c;
    s32 m;

    Init_02021ddc();
    *(s32 *)(o + 0x218) = 0;
    for (i = 0; i < ((UnkObjHead_02021ddc *)o)->fc; i++) {
        ent = ((UnkObjHead_02021ddc *)o)->f14[i];
        n = ent->f50;
        g = (u8 *)gTrack;
        c = NODES_02021ddc(g)[n].f1a;
        while (n != 0) {
            m = Track_GetPrevPathNode((Track *)g, n);
            if (c != NODES_02021ddc(g)[m].f1a) {
                break;
            }
            n = m;
        }
        switch (MissionGatesMode_GetObjectiveForNode((MissionGatesMode *)o, n)) {
        case 1:
            if (ent->f60 == 2) {
                *(s32 *)(o + 0x218) += 1;
            }
            break;
        case 2:
            if (ent->f60 == 0) {
                *(s32 *)(o + 0x218) += 1;
            }
            break;
        case 3:
            if (ent->f60 == 1) {
                *(s32 *)(o + 0x218) += 1;
            }
            break;
        case 0:
        case 4:
            *(s32 *)(o + 0x218) += 1;
            break;
        }
    }
}

#pragma thumb reset

static inline s32 Count_02021eec(const List_02021eec *l)
{
    return l->n;
}

struct Game_02021eec {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void Draw();
    virtual void v1c();
    virtual void v1d();
    virtual void Update();
    virtual void Finish();
    u32 f4;
    u8 *f8;
    List_02021eec fc;
    u8 pad18[0x1a4 - 0x18];
    u8 f1a4[0x214 - 0x1a4];
    s32 f214;
    u8 pad218[0x21c - 0x218];
    s32 f21c;
    u8 pad220[0x22c - 0x220];
    s32 f22c;
};

#pragma thumb on

static inline void Skip_02021eec(Game_02021eec *o, const List_02021eec *l)
{
    while (++o->f214 < Count_02021eec(l)) {
        if (MissionGatesMode_GetObjectiveForNode((MissionGatesMode *)o, l->tab[o->f214]->f50) != 4) {
            break;
        }
        if (!o->f1a4[o->f214]) {
            break;
        }
    }
}

void MissionGatesMode_Update(Game_02021eec *o)
{
    BOOL ok;
    s32 idx;
    Player_02021eec *p;
    s32 m;
    s32 t;

    MissionGatesMode_UpdateObjective((UnkObj_02022144 *)o, *(s32 *)(o->f8 + 0xb50));
    if (!o->f8[0xacc]) {
        idx = GateList_FindTouched((GateList *)&o->fc, o->f8);
        if (idx != -1) {
            p = o->fc.tab[idx];
            ok = TRUE;
            m = o->f22c;
            if (m != 0) {
                if (m == 4) {
                    if (idx != o->f214) {
                        ok = FALSE;
                    }
                } else {
                    t = p->f60;
                    if ((t == 2 && m != 1) || (t == 0 && m != 2) || (t == 1 && m != 3)) {
                        ok = FALSE;
                    }
                }
            }
            ((void (*)(u32, s32, s32))STAudio_Play)(ok ? 0x9dcfa1d2 : 0x330c48b6, 0, 0);
            GateList_SetPassed((u8 *)&o->fc, idx);
            if (ok) {
                o->f21c++;
                if (o->f22c == 4) {
                    Skip_02021eec(o, &o->fc);
                }
            }
            if (ok) {
                ((void (*)(void *, s32, s32))RacerCounters_Add)(o->f8 + 0x7b4, 6, 10);
                ((void (*)(void *))Hud_ShowGateScored)(*(void **)((*(u8 * *)&gRace) + 0x4c));
                HudWinStars_StartStream((s32)(*(void * *)&gHudWinStars), 10, 2);
            } else {
                ((void (*)(void *, s32, s32))RacerCounters_Add)(o->f8 + 0x7b4, 6, -5);
            }
        }
    }
    ((void (*)(Game_02021eec *))MissionMode_UpdateCrashPenalty)(o);
    ((void (*)(Game_02021eec *, s32))MissionMode_UpdateStars)(o, 1);
    if (o->f8[0xacc]) {
        o->Finish();
        ((void (*)(Game_02021eec *))MissionMode_StoreResult)(o);
        ((void (*)(void *, s32))Race_SetState)((*(u8 * *)&gRace), 3);
        ((void (*)(void *))Hud_HideOverlays)(*(void **)((*(u8 * *)&gRace) + 0x4c));
    }
    o->Update();
    if (o->f8[0xacc]) {
        ((void (*)(void *))Hud_HideGateInstruction)(*(void **)((*(u8 * *)&gRace) + 0x4c));
        if (((BOOL (*)(void *))Race_GetTimer)((*(u8 * *)&gRace))) {
            MissionEndMessages_PlayResult((s32 *)*(void **)((*(u8 * *)&gRace) + 0x5c), (s32)o->f8, 1);
            ((void (*)(void *))MissionEndMessages_ShowFinish)(*(void **)((*(u8 * *)&gRace) + 0x5c));
        } else {
            MissionEndMessages_PlayResult((s32 *)*(void **)((*(u8 * *)&gRace) + 0x5c), (s32)o->f8, 0);
            MissionMode_SetFailed((s32)o);
            MissionMode_ShowTimeOutMessage((u8 *)o);
        }
    }
    o->Draw();
}

struct UnkStruct_020220bc {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32();
};

extern "C" {

void MissionGatesMode_UpdateFinished(UnkStruct_020220bc *p) {
    MissionEndMessages_Update((MissionEndMessages *)*(void **)((*(u8 * *)&gRace) + 0x5c), FALSE);
    p->v32();
}

}

void MissionGatesMode_DrawDebugText(void *p) {
    ((void (*)(void *, s32, s32))MissionMode_unk_02021678)(p, -32, 8);
    ((void (*)(void *, s32, s32))MissionMode_unk_0202167c)(p, -32, 9);
    ((void (*)(void *, s32, s32))MissionMode_unk_02021674)(p, -32, 10);
    ((void (*)(void *, s32, s32))MissionMode_DrawDebugTimer)(p, -32, 11);
}

void MissionGatesMode_FinaliseScore(void) {
}

void MissionGatesMode_DrawFinishedDebugText(void) {
}

void MissionGatesMode_OnTimeOut(UnkStruct_02022114 *p) {
    STAudio_Play((const char *)0xc1489c3f, 0, 0);
    ((void (*)(UnkStruct_02022114 *))MissionMode_FinishAllRacers)(p);
    RacerCounters_Set((UnkStruct_020208e0 *)(p->f8 + 0x7b4), 6, 0, 1);
}

#define NODES_02022144(g) ((*(UnkList_02022144 **)((g) + 0x2658))->nodes)

void MissionGatesMode_UpdateObjective(UnkObj_02022144 *o, s32 n) {
    u8 *g = (*(u8 * *)&gTrack);
    u32 c = NODES_02022144(g)[n].f1a;
    s32 m;
    s32 k;

    while (n != 0) {
        m = Track_GetPrevPathNode((Track *)g, n);
        if (c != NODES_02022144(g)[m].f1a) {
            break;
        }
        n = m;
    }
    k = MissionGatesMode_GetObjectiveForNode((MissionGatesMode *)o, n);
    if (k == o->f22c) {
        return;
    }
    if (k == 4) {
        UnkNode_02022144 *nodes = NODES_02022144((*(u8 * *)&gTrack));
        s32 d = nodes[n].f1c;
        s32 cnt = o->fc;
        s32 i;
        for (i = 0; i < cnt; i++) {
            if (nodes[o->f14[i]->f50].f1c >= d) {
                for (o->f214 = i; o->f214 < o->fc; o->f214++) {
                    if (MissionGatesMode_GetObjectiveForNode((MissionGatesMode *)o, o->f14[o->f214]->f50) != 4) {
                        break;
                    }
                    if (o->f1a4[o->f214] == 0) {
                        break;
                    }
                }
                break;
            }
        }
    }
    o->f22c = k;
    if (k == 1) {
        ((void (*)(void *))Hud_ShowUseRedGates)(*(void **)((*(u8 * *)&gRace) + 0x4c));
    } else if (k == 3) {
        ((void (*)(void *))Hud_ShowUseYellowGates)(*(void **)((*(u8 * *)&gRace) + 0x4c));
    } else if (k == 2) {
        ((void (*)(void *))Hud_ShowUseGreenGates)(*(void **)((*(u8 * *)&gRace) + 0x4c));
    } else {
        ((void (*)(void *))Hud_ShowUseAnyGate)(*(void **)((*(u8 * *)&gRace) + 0x4c));
    }
    STAudio_Play((const char *)0xa85584dd, 0, 0);
}

s32 MissionGatesMode_GetObjectiveForNode(MissionGatesMode *p, s32 idx) {
    s32 r = 0;
    u32 type = (*(UnkTable_02022270 **)((*(u8 * *)&gTrack) + 0x2658))->base[idx].type;
    if (type == 3) {
        r = 1;
    } else if (type == 1) {
        r = 2;
    } else if (type == 2) {
        r = 3;
    } else if (type == 4) {
        s32 m = (p->randomAdd + p->randomMul * idx) % 3;
        if (m == 0) {
            r = 1;
        } else if (m == 1) {
            r = 2;
        } else {
            r = 3;
        }
    } else if (type == 5) {
        r = 4;
    }
    return r;
}

static inline void BaseInit_020222d8(UnkStruct_020222d8 *p) {
    p->vt = MissionMode_vtable;
    p->f8 = 0;
    p->f208 = 0;
    p->f210 = 0;
    p->f20c = 0;
    p->f211 = 0;
    p->f212 = 0;
}

UnkStruct_020222d8 *MissionDriftMode_ctor(UnkStruct_020222d8 *p) {
    BaseInit_020222d8(p);
    p->vt = MissionDriftMode_vtable;
    return p;
}

void MissionDriftMode_Init(s32 p0) {
    MissionMode_Init((MissionMode *)p0);
    Hud_AddMissionElements((void *)*(u32 *)((u8 *)*(u32 *)((u8 *)&gRace) + 0x4c), 6);
    Race_SetTimer(*(u32 *)((u8 *)&gRace), *(u32 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0xb20), 1);
    *(u8 *)((u8 *)p0 + 0x213) = 0;
}

#pragma thumb reset

struct Game_02022344 {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void Draw();
    virtual void v1c();
    virtual void v1d();
    virtual void Update();
    virtual void Finish();
    u32 f4;
    u8 *f8;
    List_02022344 fc;
    u8 pad10[0x20c - 0x10];
    s32 f20c;
    u8 pad210[0x213 - 0x210];
    u8 f213;
};

#define F32_02022344(p, o) (*(s32 *)((p) + (o)))

#pragma thumb on
static inline void SetGauge_02022344(u8 *r, s32 v) { ((void (*)(void *, s32, s32, s32))RacerCounters_Set)(r + 0x7b4, 6, v, 1); }

void MissionDriftMode_Update(Game_02022344 *o)
{
    s32 r;
    u8 f;
    fx32 v;
    fx32 s;
    fx32 t;
    s32 x;

    r = MissionMode_UpdateCrashPenalty((UnkStruct_02021420 *)o);
    f = o->f213;
    o->f213 = 0;
    if (o->f8[0x85a]) {
        if (o->f20c >= 0) {
            v = F32_02022344(o->f8, 0x8cc);
            s = F32_02022344(o->f8, 0x6e8);
            if (v < 0) {
                v = -v;
            }
            t = ((fx32 (*)(fx32, fx32))FX_Div)(FX_Mul(v, data_02104fa8.f18), s);
            if (t > data_02104fa8.f24) {
                t = 0x1000;
            }
            x = FX_Mul(FX_Mul(FX_Mul(FX_Mul(FX_Mul(F32_02022344(o->f8, 0x8c4), data_02104fa8.f8), data_02104fa8.f20), t), data_02104fa8.f2c), data_02104fa8.f4) >> 12;
            o->f20c += x;
            ((void (*)(void *, s32, s32))RacerCounters_Add)(o->f8 + 0x7b4, 6, x);
            if (r > 0) {
                f = 1;
            }
            if (!f && o->f8[0x120]) {
                HudWinStars_RequestStars((u8 *)(*(void * *)&gHudWinStars), 1);
            }
        }
    } else {
        o->f20c = 0;
    }
    if (f) {
        if (o->f20c > 0) {
            ((void (*)(u32, s32, s32))STAudio_Play)(0x330c48b6, 0, 0);
        }
        { s32 m = *(volatile s32 *)(o->f8 + 0x7d0) - o->f20c; ((void (*)(void *, s32, s32, s32))RacerCounters_Set)(o->f8 + 0x7b4, 6, m, 1); }
        o->f20c = -1;
    }
    if (!o->f8[0xacc]) {
        ((void (*)(List_02022344 *, void *))GateList_Update)(&o->fc, o->f8);
    }
    MissionMode_UpdateStars((UnkStruct_020215d0 *)o, 1);
    if (o->f8[0xacc]) {
        o->Finish();
        MissionMode_StoreResult((UnkStruct_0202156c *)o);
        ((void (*)(void *, s32))Race_SetState)((*(u8 * *)&gRace), 3);
        ((void (*)(void *))Hud_HideOverlays)(*(void **)((*(u8 * *)&gRace) + 0x4c));
    }
    o->Update();
    if (o->f8[0xacc]) {
        if (Race_GetTimer((s32)(*(u8 * *)&gRace))) {
            MissionEndMessages_PlayResult((s32 *)*(void **)((*(u8 * *)&gRace) + 0x5c), (s32)o->f8, 1);
            ((void (*)(void *))MissionEndMessages_ShowFinish)(*(void **)((*(u8 * *)&gRace) + 0x5c));
        } else {
            MissionEndMessages_PlayResult((s32 *)*(void **)((*(u8 * *)&gRace) + 0x5c), (s32)o->f8, 0);
            MissionMode_SetFailed((s32)o);
            MissionMode_ShowTimeOutMessage((u8 *)o);
        }
    }
    o->Draw();
}
#pragma thumb reset

