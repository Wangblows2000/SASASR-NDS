// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Race/GameMode.h"
#include "engine/Audio/STAudio.h"
#include "game/HUD/Hud.h"
#include "game/Mission/MissionEndMessages.h"
#include "game/Race/Race.h"
#include "game/Race/RacerCounters.h"
#include "game/Racer/Racer.h"

typedef struct UnkEnt_02022630 UnkEnt_02022630;
typedef struct UnkStruct_02030c44_Race_SetState UnkStruct_02030c44_Race_SetState;

struct UnkEnt_02022630 {
    u8 pad0[0x64];
    s32 f64;
};

#pragma thumb on

void MissionDriftMode_DrawDebugText(s32 p0) {
    ((s32 (*)(...))MissionMode_unk_02021678)(p0, -32, 7);
    ((s32 (*)(...))MissionMode_unk_0202167c)(p0, -32, 8);
    ((s32 (*)(...))MissionMode_unk_02021674)(p0, -32, 9);
}

void MissionDriftMode_FinaliseScore(void) {
}

void MissionDriftMode_DrawFinishedDebugText(s32 p0) {
    ((s32 (*)(...))MissionMode_unk_02021674)(p0, 0xd, 7);
    ((s32 (*)(...))MissionMode_unk_02021678)(p0, 0xd, 8);
}

void MissionDriftMode_OnTimeOut(u8 *p0) {
    RacerCounters_Set((UnkStruct_020208e0 *)(*(u32 *)((u8 *)p0 + 0x8) + 0x7b4), 6, 0, 1);
    Racer_FinishRace((Racer *)*(u32 *)((u8 *)p0 + 0x8), 1, 0);
    STAudio_Play((const char *)0xc1489c3f, 0, 0);
}

void MissionDriftMode_OnWallHit(u8 *p0, s32 p1) {
    if ((s32)p1 == *(u32 *)((u8 *)p0 + 0x8)) {
        *(u8 *)((u8 *)p0 + 0x213) = 1;
    }
}

void MissionDriftMode_OnRacerCollision(u8 *p0, s32 p1) {
    if ((s32)p1 == *(u32 *)((u8 *)p0 + 0x8)) {
        *(u8 *)((u8 *)p0 + 0x213) = 1;
    }
}

void MissionDriftMode_OnRacerRespawned(u8 *p0, s32 p1) {
    if ((s32)p1 == *(u32 *)((u8 *)p0 + 0x8)) {
        *(u8 *)((u8 *)p0 + 0x213) = 1;
    }
}

s32 MissionCollectMode_ctor(u8 *p0) {
    *(u32 *)p0 = (u32)MissionMode_vtable;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0x208) = 0;
    *(u8 *)((u8 *)p0 + 0x210) = 0;
    *(u32 *)((u8 *)p0 + 0x20c) = 0;
    *(u8 *)((u8 *)p0 + 0x211) = 0;
    *(u8 *)((u8 *)p0 + 0x212) = 0;
    *(u32 *)p0 = (u32)MissionCollectMode_vtable;
    return (s32)p0;
}

void MissionCollectMode_Init(s32 p0) {
    MissionMode_Init((MissionMode *)p0);
    Hud_AddMissionElements((void *)*(u32 *)((u8 *)*(u32 *)((u8 *)&gRace) + 0x4c), 7);
    Race_SetTimer(*(u32 *)((u8 *)&gRace), *(u32 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0xb20), 1);
    *(u32 *)((u8 *)p0 + 0x214) = 0;
    *(u32 *)((u8 *)p0 + 0x218) = 0;
}

struct UnkObj_02022630 {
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
    UnkEnt_02022630 *f14[4];
    u8 pad24[0x218 - 0x24];
    s32 f218;
};

extern "C" {

void MissionCollectMode_Update(UnkObj_02022630 *o)
{
    if (o->f8[0xacc] == 0) {
        ((s32 (*)(void *, void *))GateList_Update)(&o->fc, o->f8);
    }
    RacerCounters_Set((UnkStruct_020208e0 *)(o->f8 + 0x7b4), 6, *(s32 *)(o->f8 + 0x7d8) * 10, 1);
    if (o->f218 == 0) {
        ((void (*)(UnkObj_02022630 *))MissionMode_FinishAllRacers)(o);
    }
    MissionMode_UpdateStars((UnkStruct_020215d0 *)o, 1);
    if (o->f8[0xacc] != 0) {
        o->v31();
        MissionMode_StoreResult((UnkStruct_0202156c *)o);
        Race_SetState((UnkStruct_02030c44_Race_SetState *)(*(u8 * *)&gRace), 3);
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

#pragma thumb reset

