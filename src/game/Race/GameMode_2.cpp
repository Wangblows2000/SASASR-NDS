// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Race/GameMode.h"
#include "game/HUD/Hud.h"
#include "game/Race/Race.h"
#include "game/Racer/Racer.h"
#include "game/Results/ResultsPanel.h"

typedef struct UnkStruct_0200dcf4_ResultsPanel_Update UnkStruct_0200dcf4_ResultsPanel_Update;
typedef struct UnkStruct_02030c44_Race_SetState UnkStruct_02030c44_Race_SetState;

#pragma thumb on

struct UnkObj_02020a64 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26();
    virtual void v27();
    virtual void v28(s32);
};

extern "C" {

void RaceMode_Update(UnkObj_02020a64 *o)
{
    s32 i;
    u8 *e;

    Race_CountStillRacing((Race *)(*(u8 * *)&gRace));
    o->v27();
    for (i = 0; i < *(s32 *)((*(u8 * *)&gRace) + 0x774); i++) {
        e = (u8 *)gRacers[i];
        if (e[0xacc] != 0) {
            if ((*(u8 * *)&gRace)[0x785] == 0) {
                (*(u8 * *)&gRace)[0x785] = 1;
            }
            if (*(s32 *)(e + 0x834) == 0) {
                Race_SetState((UnkStruct_02030c44_Race_SetState *)(*(u8 * *)&gRace), 3);
                ((void (*)(void *))Hud_HideOverlays)(*(void **)((*(u8 * *)&gRace) + 0x4c));
                ResultsPanel_Open((ResultsPanel *)*(void **)((*(u8 * *)&gRace) + 0x58), *(s32 *)(e + 0xb58));
                Race_SendRacerResult((Race *)(*(u8 * *)&gRace), (Racer *)e);
                o->v28(*(s32 *)(e + 0xaa8));
                o->v8();
            }
        }
    }
}

}

void RaceMode_UpdateFinished(void) {
    s32 t0 = Race_CountStillRacing((Race *)*(u32 *)((u8 *)&gRace));
    s32 v1 = 1;
    if (t0 == 0) {
        v1 = 0;
    }
    ResultsPanel_Update((UnkStruct_0200dcf4_ResultsPanel_Update *)*(u32 *)((u8 *)*(u32 *)((u8 *)&gRace) + 0x58), v1);
}

void RaceMode_OnTimeOut(void) {
    s32 i;
    for (i = 0; i < *(s32 *)((*(u8 * *)&gRace) + 0x774); i++) {
        u8 *obj = (u8 *)gRacers[i];
        if (obj[0xacc] == 0) {
            Racer_FinishRace((Racer *)obj, 0, 0);
            obj[0xace] = 1;
        }
    }
}

#pragma thumb reset

