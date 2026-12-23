// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Race/GameMode.h"
#include "engine/Audio/STAudio.h"
#include "game/HUD/Hud.h"
#include "game/HUD/HudMinimap.h"
#include "game/HUD/MinimapItem.h"
#include "game/Items/Projectile.h"
#include "game/Mission/MissionEndMessages.h"
#include "game/Race/Race.h"
#include "game/Race/RacerCounters.h"
#include "game/Racer/Racer.h"

typedef struct Info_02022d3c Info_02022d3c;
typedef struct Obj_0202d678_Racer_CreateHealthProps Obj_0202d678_Racer_CreateHealthProps;
typedef struct UnkEnt_02023010 UnkEnt_02023010;
typedef struct UnkStruct_0202d7a4_Racer_SetHealth UnkStruct_0202d7a4_Racer_SetHealth;
typedef struct UnkStruct_02030c44_Race_SetState UnkStruct_02030c44_Race_SetState;

struct Info_02022d3c {
    u8 pad0[0x18];
    s32 f18;
};

struct UnkEnt_02023010 {
    u8 pad0[0x64];
    s32 f64;
};

#pragma thumb on

void MissionAirTargetMode_DrawDebugText(s32 p0) {
    ((s32 (*)(...))MissionMode_unk_02021678)(p0, -32, 8);
    ((s32 (*)(...))MissionMode_unk_0202167c)(p0, -32, 9);
    ((s32 (*)(...))MissionMode_unk_02021674)(p0, -32, 0xa);
    ((s32 (*)(...))MissionMode_DrawDebugTimer)(p0, -32, 0xb);
}

void MissionAirTargetMode_FinaliseScore(void) {
}

void MissionAirTargetMode_DrawFinishedDebugText(s32 p0) {
    ((s32 (*)(...))MissionMode_unk_02021678)(p0, 0xd, 8);
    ((s32 (*)(...))MissionMode_unk_02021674)(p0, 0xd, 9);
}

void MissionAirTargetMode_OnTimeOut(u8 *p0) {
    Racer_FinishRace((Racer *)*(u32 *)((u8 *)p0 + 0x8), 1, 0);
    STAudio_Play((const char *)0xc1489c3f, 0, 0);
}

#pragma thumb reset

extern "C" {
/* w13: 64-bit LCG random context (gRandom) and the g-state at gGameData+0xb0c. */

static inline u32 Rand32_w13(UnkRand_w13 *c, u32 max) {
    c->x = c->mul * c->x + c->add;
    if (max == 0) {
        return (u32)(c->x >> 32);
    }
    return (u32)(((c->x >> 32) * max) >> 32);
}

}

struct Item_02022d3c {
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
    virtual void Start(s32 a);
    u8 pad4[0x40 - 4];
    Info_02022d3c *f40;
};

struct UnkStruct_02022d3c_MissionAirTargetMode_AdvanceTargets {
    u8 pad0[0xc];
    s32 n;
    u8 pad10[4];
    Item_02022d3c *tab[(0x214 - 0x14) / 4];
    s32 order[3];
    MinimapItem slots[3];
};

#pragma thumb on

void MissionAirTargetMode_AdvanceTargets(UnkStruct_02022d3c_MissionAirTargetMode_AdvanceTargets *o, u8 reset)
{
    s32 n;
    s32 last;
    s32 m;
    s32 i;
    s32 j;
    BOOL dup;
    Item_02022d3c *it;

    n = o->n;
    if (n == 0) {
        return;
    }
    if (n > 3) {
        n = 3;
    }
    if (reset) {
        for (i = 0; i < 3; i++) {
            o->order[i] = -1;
        }
    }
    if (!reset) {
        o->tab[o->order[0]]->Start(0);
    }
    last = o->order[0];
    if (o->n <= 3) {
        last = -2;
    }
    m = n - 1;
    do {
        for (i = 0; i < n - 1; i++) {
            o->order[i] = o->order[i + 1];
        }
        do {
            o->order[(u32)m] = Rand32_w13((UnkRand_w13 *)&gRandom, o->n);
            dup = last == o->order[(u32)m];
            for (j = 0; j < n - 1; j++) {
                if (o->order[j] == o->order[(u32)m]) {
                    dup = TRUE;
                    break;
                }
            }
        } while (dup);
    } while (o->order[0] == -1);
    for (i = 0; i < n; i++) {
        it = o->tab[o->order[i]];
        it->Start(1);
        it->f40->f18 = i;
    }
    if (reset) {
        for (i = 0; i < n; i++) {
            MinimapItem_Init(&o->slots[i], 5, (s32)o->tab[o->order[i]], (s32)data_02105d20);
            ((void (*)(MinimapItem *, s32))MinimapItem_SetCell)(&o->slots[i], i);
            Minimap_AddItem((u8 *)gMinimap, (u8 *)&o->slots[i]);
        }
    } else {
        for (i = 0; i < n; i++) {
            MinimapItem_SetOwner((u8 *)&o->slots[i], (s32)o->tab[o->order[i]]);
        }
    }
}

s32 MissionBattleMode_ctor(u8 *p0) {
    *(u32 *)p0 = (u32)MissionMode_vtable;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0x208) = 0;
    *(u8 *)((u8 *)p0 + 0x210) = 0;
    *(u32 *)((u8 *)p0 + 0x20c) = 0;
    *(u8 *)((u8 *)p0 + 0x211) = 0;
    *(u8 *)((u8 *)p0 + 0x212) = 0;
    *(u32 *)p0 = (u32)MissionBattleMode_vtable;
    return (s32)p0;
}

void MissionBattleMode_Init(UnkStruct_02022f50 *p) {
    s32 i, j;
    MissionMode_Init((MissionMode *)p);
    Race_SetTimer((s32)(*(u8 * *)&gRace), *(u32 *)((*(u8 * *)&gGameData) + 0xb20), 1);
    Hud_AddMissionElements(*(void **)((*(u8 * *)&gRace) + 0x4c), 10);
    (*(u8 * *)&gGameData)[0xbcb] = 1;
    for (i = 0; i < 6; i++) {
        p->f218[i] = 3;
    }
    p->f214 = *(s32 *)((*(u8 * *)&gRace) + 0x774);
    p->f230 = 300;
    for (j = 0; j < p->f214; j++) {
        u8 *e = (u8 *)gRacers[j];
        if (e != p->f8 && *(s32 *)(e + 0x834) == 1) {
            Racer_SetAiChaseLocalRacer((s32)e);
        }
        Racer_CreateHealthProps((Obj_0202d678_Racer_CreateHealthProps *)e);
        Racer_SetHealth((UnkStruct_0202d7a4_Racer_SetHealth *)e, p->f218[j]);
    }
}

struct UnkObj_02023010 {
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
    union {
        u8 fc[8];
        s32 fc_cnt;
    };
    UnkEnt_02023010 *f14[(0x214 - 0x14) / 4];
    s32 f214;
};

extern "C" {

void MissionBattleMode_Update(UnkObj_02023010 *o)
{
    s32 x;

    if (o->f8[0xacc] == 0) {
        Race_CountStillRacing((Race *)(*(u8 * *)&gRace));
    }
    MissionBattleMode_GiveMineToRacerAhead((UnkObj_02023270 *)o);
    if (o->f214 <= 1) {
        ((void (*)(UnkObj_02023010 *))MissionMode_FinishAllRacers)(o);
    }
    x = 11 - Race_CountNotEliminated((Race *)(*(u8 * *)&gRace));
    if (o->f8[0xace] != 0) {
        x--;
    }
    ((void (*)(u8 *, s32, s32, s32))RacerCounters_Set)(o->f8 + 0x7b4, 6, x, 1);
    MissionMode_UpdateStars((UnkStruct_020215d0 *)o, 0);
    if (o->f8[0xacc] != 0) {
        o->v31();
        MissionMode_StoreResult((UnkStruct_0202156c *)o);
        Race_SetState((UnkStruct_02030c44_Race_SetState *)(*(u8 * *)&gRace), 3);
        ((void (*)(void *))Hud_HideOverlays)(*(void **)((*(u8 * *)&gRace) + 0x4c));
    }
    o->v30();
    if (o->f8[0xacc] != 0) {
        if (*(s32 *)((*(u8 * *)&gGameData) + 0xb20) == 0 || Race_GetTimer((s32)(*(u8 * *)&gRace))) {
            if (*(s32 *)(o->f8 + 0xb58) < *(s32 *)((*(u8 * *)&gRace) + 0x774)) {
                MissionEndMessages_PlayResult((s32 *)*(void **)((*(u8 * *)&gRace) + 0x5c), (s32)o->f8, 1);
            } else {
                MissionEndMessages_PlayResult((s32 *)*(void **)((*(u8 * *)&gRace) + 0x5c), (s32)o->f8, 0);
                MissionMode_SetFailed((s32)o);
            }
            MissionEndMessages_ShowPlace(*(void **)((*(u8 * *)&gRace) + 0x5c), *(s32 *)(o->f8 + 0xb58));
        } else {
            MissionEndMessages_PlayResult((s32 *)*(void **)((*(u8 * *)&gRace) + 0x5c), (s32)o->f8, 0);
            MissionMode_SetFailed((s32)o);
            MissionMode_ShowTimeOutMessage((u8 *)o);
        }
    }
    o->v27();
}

}

#pragma thumb reset

