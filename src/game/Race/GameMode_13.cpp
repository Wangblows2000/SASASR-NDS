// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Race/GameMode.h"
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

typedef struct UnkEnt_02023f34 UnkEnt_02023f34;
typedef struct UnkStruct_02030c44_Race_SetState UnkStruct_02030c44_Race_SetState;

struct UnkEnt_02023f34 {
    u8 pad0[0x64];
    s32 f64;
};

#pragma thumb on

struct UnkObj_02023f34 {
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
    u32 f10;
    UnkEnt_02023f34 *f14[4];
};

extern "C" {

void NetEliminatorMode_Update(UnkObj_02023f34 *o)
{
#ifdef PLATFORM_DC
    if (LocalMode_UpdateEliminator(o)) {
        return;
    }
#endif
    s32 r = Race_CountStillRacing((Race *)(*(u8 * *)&gRace));
    s32 d = *(s32 *)((*(u8 * *)&gRace) + 0x774) - *(s32 *)(o->f8 + 0xb58);

    RacerCounters_Set((UnkStruct_020208e0 *)(o->f8 + 0x7b4), 6, d, 1);
    RacerCounters_Set((UnkStruct_020208e0 *)(o->f8 + 0x7b4), 10, d, 1);
    ((void (*)(UnkObj_02023f34 *))NetEliminatorMode_EliminateDisconnectedRacers)(o);
    if (r <= 1 && o->f8[0xacc] == 0) {
        if (NetSession_GetRemotePlayerMask((u8 *)NetManager_GetSession((u8 *)(*(void * *)data_027e018c))) != 0 || o->f10++ >= 10) {
            Racer_AddRaceTime((Racer *)o->f8, *(s32 *)((*(u8 * *)&gGameData) + 0xb20));
            Racer_FinishRace((Racer *)o->f8, 1, 0);
        }
    }
    if (o->f8[0xacc] != 0) {
        Race_SetState((UnkStruct_02030c44_Race_SetState *)(*(u8 * *)&gRace), 3);
        ((void (*)(void *))Hud_HideOverlays)(*(void **)((*(u8 * *)&gRace) + 0x4c));
        ResultsPanel_Open((ResultsPanel *)*(void **)((*(u8 * *)&gRace) + 0x58), *(s32 *)(o->f8 + 0xb58));
        o->f10 = *(u32 *)DSSHARED(0x02fffc3c);
    } else if (r == *(s32 *)(o->f8 + 0xb58)) {
        o->v27();
    }
    o->v30();
}

}

void NetEliminatorMode_EliminateDisconnectedRacers(void) {
    s32 i;
    for (i = 0; i < *(s32 *)((*(u8 * *)&gRace) + 0x774); i++) {
        u8 *e = (u8 *)gRacers[i];
        if (e != NULL && Racer_IsDisconnected((s32)e) && e[0xace] == 0) {
            u32 t = *(volatile u32 *)DSSHARED(0x02fffc3c);
            t -= NetSession_GetStartTime(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)));
            Racer_AddRaceTime((Racer *)e, t - *(u32 *)(e + 0xaa8));
            Racer_FinishRace((Racer *)e, 1, 1);
            e[0x810] = 0;
            e[0xace] = 1;
        }
    }
}
#pragma thumb reset

