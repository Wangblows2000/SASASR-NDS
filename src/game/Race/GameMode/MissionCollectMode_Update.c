// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkEnt_02022630 {
    u8 pad0[0x64];
    s32 f64;
};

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

extern u8 *gRace;
extern u8 *gRacers[];

s32 GateList_Update(void *);
void RacerCounters_Set(u8 *, s32, s32, s32);
void MissionMode_FinishAllRacers(UnkObj_02022630 *);
void MissionMode_UpdateCrashPenalty(UnkObj_02022630 *);
void MissionMode_UpdateStars(UnkObj_02022630 *, s32);
BOOL Race_GetTimer(u8 *);
void MissionEndMessages_ShowFinish(void *);
void Race_SetTimer(u8 *, s32, s32);
void MissionMode_StoreResult(UnkObj_02022630 *);
void Race_SetState(u8 *, s32);
void Hud_HideOverlays(void *);
void MissionEndMessages_PlayResult(void *, u8 *, s32);
void MissionEndMessages_ShowPlace(void *, s32);
void MissionMode_SetFailed(UnkObj_02022630 *);
void MissionMode_ShowTimeOutMessage(UnkObj_02022630 *);

void MissionCollectMode_Update(UnkObj_02022630 *o)
{
    if (o->f8[0xacc] == 0) {
        GateList_Update(&o->fc);
    }
    RacerCounters_Set(o->f8 + 0x7b4, 6, *(s32 *)(o->f8 + 0x7d8) * 10, 1);
    if (o->f218 == 0) {
        MissionMode_FinishAllRacers(o);
    }
    MissionMode_UpdateStars(o, 1);
    if (o->f8[0xacc] != 0) {
        o->v31();
        MissionMode_StoreResult(o);
        Race_SetState(gRace, 3);
        Hud_HideOverlays(*(void **)(gRace + 0x4c));
    }
    o->v30();
    if (o->f8[0xacc] != 0) {
        if (Race_GetTimer(gRace)) {
            MissionEndMessages_PlayResult(*(void **)(gRace + 0x5c), o->f8, 1);
            MissionEndMessages_ShowFinish(*(void **)(gRace + 0x5c));
        } else {
            MissionEndMessages_PlayResult(*(void **)(gRace + 0x5c), o->f8, 0);
            MissionMode_SetFailed(o);
            MissionMode_ShowTimeOutMessage(o);
        }
    }
    o->v27();
}

}

#pragma thumb reset
