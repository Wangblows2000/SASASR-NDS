// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Race/GameMode.h"
#include "engine/Audio/STAudio.h"
#include "game/HUD/Hud.h"
#include "game/HUD/HudWinStars.h"
#include "game/Mission/MissionEndMessages.h"
#include "game/Race/Race.h"
#include "game/Race/RacerCounters.h"

typedef struct UnkEnt_02022bb4 UnkEnt_02022bb4;
typedef struct UnkStruct_02022d3c_MissionAirTargetMode_AdvanceTargets UnkStruct_02022d3c_MissionAirTargetMode_AdvanceTargets;
typedef struct UnkStruct_02030c44_Race_SetState UnkStruct_02030c44_Race_SetState;

struct UnkEnt_02022bb4 {
    u8 pad0[0x64];
    s32 f64;
};

#pragma thumb on

struct UnkObj_02022bb4 {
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
    UnkEnt_02022bb4 *f14[(0x214 - 0x14) / 4];
    s32 f214;
};

extern "C" {

void MissionAirTargetMode_Update(UnkObj_02022bb4 *o)
{
    if (o->f8[0xacc] == 0 && o->fc_cnt > 0 && GateList_IsTouching(&o->fc, (UnkObj_02020fd0 *)o->f8, (UnkObj_02020fd0 *)o->f14[o->f214])) {
        ((void (*)(u8 *, s32, s32))RacerCounters_Add)(o->f8 + 0x7b4, 6, 1);
        ((void (*)(u32, s32, s32))STAudio_Play)(0x9dcfa1d2, 0, 0);
        ((void (*)(void *))Hud_ShowGateScored)(*(void **)((*(u8 * *)&gRace) + 0x4c));
        MissionAirTargetMode_AdvanceTargets((UnkStruct_02022d3c_MissionAirTargetMode_AdvanceTargets *)o, 0);
        HudWinStars_StartStream((s32)(*(void * *)&gHudWinStars), 10, 2);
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
        if (*(s32 *)(o->f8 + 0x7e0) >= 1) {
            MissionEndMessages_PlayResult((s32 *)*(void **)((*(u8 * *)&gRace) + 0x5c), (s32)o->f8, 1);
            ((void (*)(void *))MissionEndMessages_ShowFinish)(*(void **)((*(u8 * *)&gRace) + 0x5c));
        } else {
            MissionEndMessages_PlayResult((s32 *)*(void **)((*(u8 * *)&gRace) + 0x5c), (s32)o->f8, 0);
            ((void (*)(void *))MissionEndMessages_ShowTimeUp)(*(void **)((*(u8 * *)&gRace) + 0x5c));
            MissionMode_SetFailed((s32)o);
        }
    }
    o->v27();
}

}

#pragma thumb reset
