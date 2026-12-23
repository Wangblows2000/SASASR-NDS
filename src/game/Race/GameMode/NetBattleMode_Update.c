// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkEnt_02024470 {
    u8 pad0[0x64];
    s32 f64;
};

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

extern u8 *gRace;
extern u8 *gRacers[];

s32 GateList_Update(void *);
void RacerCounters_Add(u8 *, s32, s32);
void Hud_ShowGateScored(void *);
void HudWinStars_StartStream(void *, s32, s32);
void MissionMode_UpdateCrashPenalty(UnkObj_02024470 *);
void MissionMode_UpdateStars(UnkObj_02024470 *, s32);
BOOL Race_GetTimer(u8 *);
s32 Race_CountStillRacing(u8 *);
void RacerCounters_Set(u8 *, s32, s32, s32);
void NetBattleMode_EliminateDisconnectedRacers(UnkObj_02024470 *);
void NetBattleMode_SortRanking(UnkObj_02024470 *);
void *NetManager_GetSession(void *);
s32 NetSession_GetRemotePlayerMask(void *);
void Racer_AddRaceTime(u8 *, s32);
void Racer_FinishRace(u8 *, s32, s32);
void ResultsPanel_Open(void *, s32);
extern void *data_027e018c;
extern u8 *gGameData;
void MissionEndMessages_ShowFinish(void *);
extern void *gHudWinStars;
void Race_SetTimer(u8 *, s32, s32);
void MissionMode_StoreResult(UnkObj_02024470 *);
void Race_SetState(u8 *, s32);
void Hud_HideOverlays(void *);
void MissionEndMessages_PlayResult(void *, u8 *, s32);
void MissionEndMessages_ShowPlace(void *, s32);
void MissionMode_SetFailed(UnkObj_02024470 *);
void MissionMode_ShowTimeOutMessage(UnkObj_02024470 *);

void NetBattleMode_Update(UnkObj_02024470 *o)
{
    s32 r = Race_CountStillRacing(gRace);
    s32 v;

    NetBattleMode_EliminateDisconnectedRacers(o);
    if (r <= 1 && o->f8[0xacc] == 0) {
        if (NetSession_GetRemotePlayerMask(NetManager_GetSession(data_027e018c)) != 0 || o->f20++ >= 10) {
            Racer_AddRaceTime(o->f8, 0x708);
            Racer_FinishRace(o->f8, 1, 0);
        }
    }
    if (o->f8[0xacc] != 0) {
        Race_SetState(gRace, 3);
        Hud_HideOverlays(*(void **)(gRace + 0x4c));
        o->f20 = *(u32 *)0x02fffc3c;
        ResultsPanel_Open(*(void **)(gRace + 0x58), *(s32 *)(o->f8 + 0xb58));
    }
    NetBattleMode_SortRanking(o);
    v = o->f10[*(s32 *)(o->f8 + 0x69c)];
    RacerCounters_Set(o->f8 + 0x7b4, 6, v, 1);
    RacerCounters_Set(o->f8 + 0x7b4, 10, v, 1);
    if (o->f8[0xacc] != 0) {
        o->v31();
        Race_SetState(gRace, 3);
        Hud_HideOverlays(*(void **)(gRace + 0x4c));
    }
    o->v30();
}

}

#pragma thumb reset
