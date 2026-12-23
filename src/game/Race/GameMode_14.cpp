// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Race/GameMode.h"
#include "engine/Audio/STAudio.h"
#include "game/HUD/Hud.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Network/NetManager.h"
#include "game/Network/NetSession.h"
#include "game/Race/Race.h"
#include "game/Race/RacerCounters.h"
#include "game/Racer/Racer.h"
#include "game/Results/ResultsPanel.h"
#ifdef PLATFORM_DC
#include "local_session.h"
#endif

typedef struct Obj_0202d678_Racer_CreateHealthProps Obj_0202d678_Racer_CreateHealthProps;
typedef struct UnkEnt_02024470 UnkEnt_02024470;
typedef struct UnkStruct_0202d7a4_Racer_SetHealth UnkStruct_0202d7a4_Racer_SetHealth;
typedef struct UnkStruct_02030c44_Race_SetState UnkStruct_02030c44_Race_SetState;

struct UnkEnt_02024470 {
    u8 pad0[0x64];
    s32 f64;
};

#pragma thumb on

void NetEliminatorMode_DrawDebugText(void) {
    Race_GetTimer(*(u32 *)((u8 *)&gRace));
}

void NetEliminatorMode_FinaliseScore(void) {
}

void NetEliminatorMode_OnTimeOut(UnkStruct_02024140 *p) {
#ifdef PLATFORM_DC
    if (LocalMode_TimeOutEliminator(p)) {
        return;
    }
#endif
    s32 r = Race_CountStillRacing(gRace);
    if (*(s32 *)(p->f8 + 0xb58) >= r) {
        if (*(u32 *)(p->f8 + 0xaa8) - p->fc >= *(s32 *)((*(u8 * *)&gGameData) + 0xb20) / 2) {
            Racer_FinishRace((Racer *)p->f8, 1, 0);
            p->f8[0x810] = 0;
            p->f8[0xace] = 1;
            p->f8[0x7e8] = 0;
            STAudio_Play((const char *)0xc1489c3f, 0, 0);
            return;
        }
    }
    Race_SetTimer((s32)gRace, *(u32 *)((*(u8 * *)&gGameData) + 0xb20), 1);
}

void NetEliminatorMode_WriteRacerState(void *p0, UnkStruct_020241c8 *p1, u8 *p2) {
    p1->b0 = p2[0xace];
}

void NetEliminatorMode_ReadRacerState(UnkObj_020241e8 *o, UnkA_020241e8 *a, u8 *e) {
    u8 *g;
    s32 v;

    if (e[0xace] != 0) {
        return;
    }
    if (!a->f3c_0) {
        return;
    }
    if (e[0x975] == 0) {
        e[0x975] = 1;
    }
    Racer_FinishRace((Racer *)e, 1, 1);
    e[0x810] = 0;
    e[0xace] = 1;
    e[0x7e8] = 0;
    o->fc = *(s32 *)(o->f8 + 0xaa8);
    g = (*(u8 * *)&gGameData) + 0xacc;
    if (((u32 (*)(u8 *))Race_GetTimer)((*(u8 * *)&gRace)) < *(s32 *)(g + 0x54) / 2) {
        Race_SetTimer((s32)(*(u8 * *)&gRace), *(s32 *)((*(u8 * *)&gGameData) + 0xb20), 1);
    }
    v = 0x1000;
    ((void (*)(u32, s32 *))STAudio_SetFreqOffset)(0x919ec5a3, &v);
    STAudio_Play((const char *)0x919ec5a3, 0, 0);
    if (Race_CountStillRacing((Race *)(*(u8 * *)&gRace)) > 1) {
        Hud_QueueNameMessage((s32)*(void **)((*(u8 * *)&gRace) + 0x4c), 0xe35153f9, *(s32 *)(e + 0xba0) - 100, 60);
    }
}

void NetEliminatorMode_OnNetRacerFinished(u8 *p0, s32 p1, u8 *p2) {
    if (*(u32 *)((u8 *)p2 + 0x14) != 0) {
        if (*(u8 *)((u8 *)p1 + 0xace) == 0) {
            *(u8 *)((u8 *)*(u32 *)((u8 *)p0 + 0x8) + 0x810) = 0;
            s32 t0 = *(u32 *)p2;
            if ((u32)*(u32 *)((u8 *)p0 + 0xc) < (u32)t0) {
                *(u32 *)((u8 *)p0 + 0xc) = t0;
            }
        }
    }
}

s32 NetBattleMode_ctor(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)p0 = (u32)NetBattleMode_vtable;
    return (s32)p0;
}

void NetBattleMode_Init(UnkObj_020242f0 *o) {
    s32 i;
    u8 *e;

    for (i = 0; i < *(s32 *)((*(u8 * *)&gGameData) + 0xb0c); i++) {
        o->f8 = (u8 *)gRacers[i];
        if (*(s32 *)(o->f8 + 0x834) == 0) {
            break;
        }
    }
    Hud_AddElement((Mgr_02007af4 *)*(void **)((*(u8 * *)&gRace) + 0x4c), 7, (s32)NULL);
    *(s32 *)((*(u8 * *)&gGameData) + 0xb10) = 0;
    for (i = 0; i < 4; i++) {
        o->f10[i] = 3;
        o->f24[i] = i;
    }
    (*(u8 * *)&gGameData)[0xbcb] = 1;
    *(s32 *)((*(u8 * *)&gGameData) + 0xb1c) = 0;
    for (i = 0; i < *(s32 *)((*(u8 * *)&gRace) + 0x774); i++) {
        e = (u8 *)gRacers[i];
        Racer_CreateHealthProps((Obj_0202d678_Racer_CreateHealthProps *)e);
        Racer_SetHealth((UnkStruct_0202d7a4_Racer_SetHealth *)e, o->f10[i]);
    }
    (*(u8 * *)&gGameData)[0xbd5] = 0;
    o->f20 = 0;
}

void NetBattleMode_EliminateDisconnectedRacers(NetBattleMode *p) {
    s32 i;
    for (i = 0; i < *(s32 *)((*(u8 * *)&gRace) + 0x774); i++) {
        u8 *e = (u8 *)gRacers[i];
        if (e != NULL && Racer_IsDisconnected((s32)e) && e[0xace] == 0) {
            u32 t = *(volatile u32 *)DSSHARED(0x02fffc3c);
            t -= NetSession_GetStartTime(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)));
            Racer_AddRaceTime((Racer *)e, t - *(u32 *)(e + 0xaa8));
            ((s32 *)&p->health)[*(s32 *)(e + 0x69c)] = 0;
            Racer_FinishRace((Racer *)e, 1, 1);
            e[0x810] = 0;
            e[0xace] = 1;
        }
    }
}

struct UnkObj_02024470 {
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
    u8 fc[4];
    s32 f10[4];
    u32 f20;
    UnkEnt_02024470 *f24[4];
};

extern "C" {

void NetBattleMode_Update(UnkObj_02024470 *o)
{
#ifdef PLATFORM_DC
    if (LocalMode_UpdateBattle(o)) {
        return;
    }
#endif
    s32 r = Race_CountStillRacing((Race *)(*(u8 * *)&gRace));
    s32 v;

    NetBattleMode_EliminateDisconnectedRacers((NetBattleMode *)o);
    if (r <= 1 && o->f8[0xacc] == 0) {
        if (NetSession_GetRemotePlayerMask((u8 *)NetManager_GetSession((u8 *)(*(void * *)data_027e018c))) != 0 || o->f20++ >= 10) {
            Racer_AddRaceTime((Racer *)o->f8, 0x708);
            Racer_FinishRace((Racer *)o->f8, 1, 0);
        }
    }
    if (o->f8[0xacc] != 0) {
        Race_SetState((UnkStruct_02030c44_Race_SetState *)(*(u8 * *)&gRace), 3);
        ((void (*)(void *))Hud_HideOverlays)(*(void **)((*(u8 * *)&gRace) + 0x4c));
        o->f20 = *(u32 *)DSSHARED(0x02fffc3c);
        ResultsPanel_Open((ResultsPanel *)*(void **)((*(u8 * *)&gRace) + 0x58), *(s32 *)(o->f8 + 0xb58));
    }
    NetBattleMode_SortRanking((UnkStruct_020247d0 *)o);
    v = o->f10[*(s32 *)(o->f8 + 0x69c)];
    RacerCounters_Set((UnkStruct_020208e0 *)(o->f8 + 0x7b4), 6, v, 1);
    RacerCounters_Set((UnkStruct_020208e0 *)(o->f8 + 0x7b4), 10, v, 1);
    if (o->f8[0xacc] != 0) {
        o->v31();
        Race_SetState((UnkStruct_02030c44_Race_SetState *)(*(u8 * *)&gRace), 3);
        ((void (*)(void *))Hud_HideOverlays)(*(void **)((*(u8 * *)&gRace) + 0x4c));
    }
    o->v30();
}

}

#pragma thumb reset

