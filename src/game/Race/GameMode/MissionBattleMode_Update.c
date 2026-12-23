// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkEnt_02023010 {
    u8 pad0[0x64];
    s32 f64;
};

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

extern u8 *gRace;
extern u8 *gRacers[];

BOOL GateList_IsTouching(void *, u8 *, UnkEnt_02023010 *);
void STAudio_Play(u32, s32, s32);
void MissionAirTargetMode_AdvanceTargets(UnkObj_02023010 *, s32);
void MissionEndMessages_ShowTimeUp(void *);
void RacerCounters_Add(u8 *, s32, s32);
void Hud_ShowGateScored(void *);
void HudWinStars_StartStream(void *, s32, s32);
void MissionMode_UpdateCrashPenalty(UnkObj_02023010 *);
void MissionMode_UpdateStars(UnkObj_02023010 *, s32);
BOOL Race_GetTimer(u8 *);
void Race_CountStillRacing(u8 *);
void MissionBattleMode_GiveMineToRacerAhead(UnkObj_02023010 *);
void MissionMode_FinishAllRacers(UnkObj_02023010 *);
s32 Race_CountNotEliminated(u8 *);
void RacerCounters_Set(u8 *, s32, s32, s32);
extern u8 *gGameData;
void MissionEndMessages_ShowFinish(void *);
extern void *gHudWinStars;
void Race_SetTimer(u8 *, s32, s32);
void MissionMode_StoreResult(UnkObj_02023010 *);
void Race_SetState(u8 *, s32);
void Hud_HideOverlays(void *);
void MissionEndMessages_PlayResult(void *, u8 *, s32);
void MissionEndMessages_ShowPlace(void *, s32);
void MissionMode_SetFailed(UnkObj_02023010 *);
void MissionMode_ShowTimeOutMessage(UnkObj_02023010 *);

void MissionBattleMode_Update(UnkObj_02023010 *o)
{
    s32 x;

    if (o->f8[0xacc] == 0) {
        Race_CountStillRacing(gRace);
    }
    MissionBattleMode_GiveMineToRacerAhead(o);
    if (o->f214 <= 1) {
        MissionMode_FinishAllRacers(o);
    }
    x = 11 - Race_CountNotEliminated(gRace);
    if (o->f8[0xace] != 0) {
        x--;
    }
    RacerCounters_Set(o->f8 + 0x7b4, 6, x, 1);
    MissionMode_UpdateStars(o, 0);
    if (o->f8[0xacc] != 0) {
        o->v31();
        MissionMode_StoreResult(o);
        Race_SetState(gRace, 3);
        Hud_HideOverlays(*(void **)(gRace + 0x4c));
    }
    o->v30();
    if (o->f8[0xacc] != 0) {
        if (*(s32 *)(gGameData + 0xb20) == 0 || Race_GetTimer(gRace)) {
            if (*(s32 *)(o->f8 + 0xb58) < *(s32 *)(gRace + 0x774)) {
                MissionEndMessages_PlayResult(*(void **)(gRace + 0x5c), o->f8, 1);
            } else {
                MissionEndMessages_PlayResult(*(void **)(gRace + 0x5c), o->f8, 0);
                MissionMode_SetFailed(o);
            }
            MissionEndMessages_ShowPlace(*(void **)(gRace + 0x5c), *(s32 *)(o->f8 + 0xb58));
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
