#ifndef GAME_RACE_GAMEMODE_H
#define GAME_RACE_GAMEMODE_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"
#include "game/Items/Pickup.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct GameData GameData;
typedef struct GameMode GameMode;
typedef struct Game_02021eec Game_02021eec;
typedef struct Game_02022344 Game_02022344;
typedef struct Gate Gate;
typedef struct GateList GateList;
typedef struct HudWinStars HudWinStars;
typedef struct KeyValue KeyValue;
typedef struct MissionAvoidMode MissionAvoidMode;
typedef struct MissionGatesMode MissionGatesMode;
typedef struct MissionHitContestMode MissionHitContestMode;
typedef struct MissionMode MissionMode;
typedef struct Mtx_02020fd0 Mtx_02020fd0;
typedef struct NameHash NameHash;
typedef struct NetBattleMode NetBattleMode;
typedef struct NetEliminatorMode NetEliminatorMode;
typedef struct NetMode NetMode;
typedef struct NetRaceMode NetRaceMode;
typedef struct Param_02022344 Param_02022344;
typedef struct Race Race;
typedef struct RaceMode RaceMode;
typedef struct Racer Racer;
typedef struct Random Random;
typedef struct Src_02023df0 Src_02023df0;
typedef struct TimeTrialMode TimeTrialMode;
typedef struct UnkA_020241e8 UnkA_020241e8;
typedef struct UnkClass_02022850 UnkClass_02022850;
typedef struct UnkClass_02022b34 UnkClass_02022b34;
typedef struct UnkClass_02023438 UnkClass_02023438;
typedef struct UnkClass_020239f0 UnkClass_020239f0;
typedef struct UnkClass_020240c4 UnkClass_020240c4;
typedef struct UnkClass_02024568 UnkClass_02024568;
typedef struct UnkEnt_02022144 UnkEnt_02022144;
typedef struct UnkObj_02020a64 UnkObj_02020a64;
typedef struct UnkObj_02020f0c UnkObj_02020f0c;
typedef struct UnkObj_02020fd0 UnkObj_02020fd0;
typedef struct UnkObj_0202173c UnkObj_0202173c;
typedef struct UnkObj_0202192c UnkObj_0202192c;
typedef struct UnkObj_02021b98 UnkObj_02021b98;
typedef struct UnkObj_02022144 UnkObj_02022144;
typedef struct UnkObj_02022630 UnkObj_02022630;
typedef struct UnkObj_02022bb4 UnkObj_02022bb4;
typedef struct UnkObj_02023010 UnkObj_02023010;
typedef struct UnkObj_02023170 UnkObj_02023170;
typedef struct UnkObj_02023270 UnkObj_02023270;
typedef struct UnkObj_02023e60 UnkObj_02023e60;
typedef struct UnkObj_02023f34 UnkObj_02023f34;
typedef struct UnkObj_020241e8 UnkObj_020241e8;
typedef struct UnkObj_020242f0 UnkObj_020242f0;
typedef struct UnkObj_02024470 UnkObj_02024470;
typedef struct UnkPair_020209f8 UnkPair_020209f8;
typedef struct UnkPair_02020ba0 UnkPair_02020ba0;
typedef struct UnkPair_02023b04 UnkPair_02023b04;
typedef struct UnkPair_02023e60 UnkPair_02023e60;
typedef struct UnkRand_w13 UnkRand_w13;
typedef struct UnkStruct_020208e0 UnkStruct_020208e0;
typedef struct UnkStruct_020212ec UnkStruct_020212ec;
typedef struct UnkStruct_02021420 UnkStruct_02021420;
typedef struct UnkStruct_0202156c UnkStruct_0202156c;
typedef struct UnkStruct_020215d0 UnkStruct_020215d0;
typedef struct UnkStruct_020216f4 UnkStruct_020216f4;
typedef struct UnkStruct_02021814 UnkStruct_02021814;
typedef struct UnkStruct_020218c4 UnkStruct_020218c4;
typedef struct UnkStruct_02021a04 UnkStruct_02021a04;
typedef struct UnkStruct_02021a6c UnkStruct_02021a6c;
typedef struct UnkStruct_02021b24 UnkStruct_02021b24;
typedef struct UnkStruct_02021c90 UnkStruct_02021c90;
typedef struct UnkStruct_02021cd4 UnkStruct_02021cd4;
typedef struct UnkStruct_02021d04 UnkStruct_02021d04;
typedef struct UnkStruct_020220bc UnkStruct_020220bc;
typedef struct UnkStruct_02022114 UnkStruct_02022114;
typedef struct UnkStruct_020222d8 UnkStruct_020222d8;
typedef struct UnkStruct_02022d3c_MissionAirTargetMode_AdvanceTargets UnkStruct_02022d3c_MissionAirTargetMode_AdvanceTargets;
typedef struct UnkStruct_02022f50 UnkStruct_02022f50;
typedef struct UnkStruct_02023aa8 UnkStruct_02023aa8;
typedef struct UnkStruct_02023b04 UnkStruct_02023b04;
typedef struct UnkStruct_02023b90 UnkStruct_02023b90;
typedef struct UnkStruct_02024140 UnkStruct_02024140;
typedef struct UnkStruct_020241c8 UnkStruct_020241c8;
typedef struct UnkStruct_020247d0 UnkStruct_020247d0;
typedef struct UnkStruct_Bits3c UnkStruct_Bits3c;
typedef struct UnkX_02023170 UnkX_02023170;
typedef struct VCls VCls;
typedef struct VCls38 VCls38;
typedef struct VecFx32 VecFx32;

#define KEY_ON               0x942f0586
#define KEY_OFF              0x80c03ffe
#define KEY_EASY             0xf1440399
#define KEY_MEDIUM           0xd482b029
#define KEY_HARD             0x95c8e3a9
#define KEY_RANDOM           0xac8f8972
#define KEY_BULLET           0xe2e7313c
#define KEY_INFINITE_BULLETS 0x2ccac0ed

typedef enum GameModeId {
    GAME_MODE_RACE = 0,
    GAME_MODE_TIME_TRIAL = 1,
    GAME_MODE_MISSION_RACE = 2,
    GAME_MODE_MISSION_ELIMINATOR = 3,
    GAME_MODE_MISSION_TIMED_GATES = 4,
    GAME_MODE_MISSION_GATES = 5,
    GAME_MODE_MISSION_DRIFT = 6,
    GAME_MODE_MISSION_COLLECT = 7,
    GAME_MODE_MISSION_AVOID = 8
} GameModeId;

typedef enum GateObjective {
    GATE_OBJECTIVE_ANY = 0,
    GATE_OBJECTIVE_RED = 1,
    GATE_OBJECTIVE_GREEN = 2,
    GATE_OBJECTIVE_YELLOW = 3,
    GATE_OBJECTIVE_IN_ORDER = 4
} GateObjective;

typedef enum CharacterId {
    CHARACTER_SONIC = 0,
    CHARACTER_TAILS = 1,
    CHARACTER_AMIGO = 2,
    CHARACTER_MOBO = 3,
    CHARACTER_ALEX_KIDD = 4,
    CHARACTER_RYO = 5,
    CHARACTER_SHADOW = 6,
    CHARACTER_KNUCKLES = 7,
    CHARACTER_EGGMAN = 8,
    CHARACTER_BIG_THE_CAT = 9,
    CHARACTER_AMY_ROSE = 10,
    CHARACTER_OPA_OPA = 11,
    CHARACTER_ULALA = 12,
    CHARACTER_BILLY_HATCHER = 13,
    CHARACTER_AIAI = 14,
    CHARACTER_BD_JOE = 15,
    CHARACTER_ZOMIKO = 16,
    CHARACTER_JACKY = 17,
    CHARACTER_CHUCHUS = 18,
    CHARACTER_BEAT = 19
} CharacterId;

struct GameMode {
    /* 000 */ u8 pad_0[0x4];
    /* 004 */ u32 previousTimer;  /* race timer of the last frame, frames */
};

struct GateList {
    /* 000 */ s32 count;
    /* 004 */ s32 passedCount;
    /* 008 */ Gate *items[100];
    /* 198 */ u8 passed[100];
};

struct KeyValue {
    /* 000 */ u32 key;  /* StringKey */
    /* 004 */ u32 value;  /* id, or const char * in kTrackKeys */
};

struct MissionMode {
    /* 000 */ GameMode base;
    /* 008 */ Racer *localRacer;
    /* 00c */ GateList gates;
    /* 208 */ s32 crashPenaltyTotal;  /* summed, never read in seg07 */
    /* 20c */ s32 driftScore;  /* score of the drift in progress, -1 = interrupted */
    /* 210 */ u8 isTouchingWall;
    /* 211 */ u8 resetScoreOnTimeOut;
    /* 212 */ u8 hasFailed;
    /* 213 */ u8 isDriftInterrupted;  /* only used by MissionDriftMode */
};

struct MissionAvoidMode {
    /* 000 */ MissionMode base;
};

struct MissionGatesMode {
    /* 000 */ MissionMode base;
    /* 214 */ s32 nextGate;  /* +214 for GATE_OBJECTIVE_IN_ORDER */
    /* 218 */ s32 validGateCount;
    /* 21c */ s32 correctGateCount;
    /* 220 */ s32 randomMul;  /* 0..255, colour = (add + mul * node) % 3 */
    /* 224 */ s32 randomAdd;  /* 0..255 */
    /* 228 */ s32 unk_228;  /* set to 0 only */
    /* 22c */ s32 objective;  /* GateObjective */
};

struct MissionHitContestMode {
    /* 000 */ MissionMode base;
    /* 214 */ s32 trapTotal;  /* traps created */
    /* 218 */ s32 trapsLeft;  /* 0 ends the mission */
    /* 21c */ s32 trapsHitByLocal;  /* counted only, never read here */
};

struct NetMode {
    /* 000 */ GameMode base;
    /* 008 */ Racer *localRacer;  /* first racer with controller type 0, or the last racer */
};

struct NetBattleMode {
    /* 000 */ NetMode base;
    /* 00c */ u8 unk_c[4];  /* not used here */
    /* 010 */ s32 health[4];  /* by grid index, start 3 */
    /* 020 */ u32 finishCount;  /* same two uses as in NetEliminatorMode */
    /* 024 */ s32 ranking[4];  /* grid indices, highest health first; written only, no reader in this segment */
};

struct NetEliminatorMode {
    /* 000 */ NetMode base;
    /* 00c */ u32 lastEliminationTime;  /* race time (Racer+aa8) of the last elimination */
    /* 010 */ u32 finishCount;  /* two uses: frames as last racer (finishes after 10), then the VBlank count (02fffc3c) at the own finish; the result is sent 180 frames later at the latest */
};

struct NetRaceMode {
    /* 000 */ NetMode base;
    /* 00c */ u8 unk_c;  /* set to 0 only */
    /* 00d */ u8 pad_d[0x7];
};

struct RaceMode {
    /* 000 */ GameMode base;
    /* 008 */ u8 unk_8;  /* set to 0 only */
};

struct TimeTrialMode {
    /* 000 */ GameMode base;
    /* 008 */ u8 resultsSaved;
};

struct UnkRand_w13 {
    u64 x;
    u64 mul;
    u64 add;
};

struct UnkObj_02020f0c {
    u8 pad0[0x50];
    s32 idx;
};

struct Mtx_02020fd0 {
    fx32 m[3][3];
};

struct UnkObj_02020fd0 {
    u32 f0;
    VecFx32 pos;           /* 0x004 */
    Mtx_02020fd0 mtx;           /* 0x010 */
    fx32 f34;                   /* 0x034 */
    u8 pad38[0x83c - 0x38];
    s32 type;                   /* 0x83c */
    u8 pad840[0xa60 - 0x840];
    VecFx32 base;          /* 0xa60 */
};

struct VCls38 { void (**vt)(); };

struct UnkClass_02022b34 {
    u8 pad[0xc];
    s32 fc;
    u32 f10;
    VCls38 *f14[1];
};

struct UnkObj_02023270 {
    u8 pad0[8];
    u8 *f8;
    u8 padc[0x230 - 0xc];
    s32 f230;
};

struct UnkStruct_02022f50 {
    u8 pad0[8];
    u8 *f8;
    u8 padc[0x214 - 0xc];
    s32 f214;
    s32 f218[6];
    s32 f230;
};

struct UnkX_02023170 {
    u8 pad0[0x50];
    u8 *f50;
    u8 pad54[0xa0 - 0x54];
    s32 fa0;
};

struct UnkObj_02023170 {
    u8 pad0[8];
    u8 *f8;
    u8 padc[0x214 - 0xc];
    s32 f214;
    s32 f218[8];
};

struct Param_02022344 {
    u8 pad0[4];
    fx32 f4;
    fx32 f8;
    u8 padc[0x18 - 0xc];
    fx32 f18;
    u8 pad1c[0x20 - 0x1c];
    fx32 f20;
    fx32 f24;
    u8 pad28[0x2c - 0x28];
    fx32 f2c;
};

struct UnkStruct_020222d8 {
    void *vt;
    u8 pad4[4];
    u32 f8;
    u8 padc[0x1fc];
    u32 f208;
    u32 f20c;
    u8 f210;
    u8 f211;
    u8 f212;
};

struct UnkStruct_02021a6c {
    u8 pad0[8];
    u8 *f8;
};

struct UnkStruct_020218c4 {
    void *vt;
    u8 pad4[4];
    u32 f8;
    u8 padc[0x1fc];
    u32 f208;
    u32 f20c;
    u8 f210;
    u8 f211;
    u8 f212;
};

struct UnkStruct_02022114 {
    u8 pad0[8];
    u8 *f8;
};

struct UnkEnt_02022144 {
    u8 pad0[0x50];
    s32 f50;
};

struct UnkObj_02022144 {
    u8 pad0[0xc];
    s32 fc;
    u8 pad10[4];
    UnkEnt_02022144 *f14[0x1a4 - 0x14 >> 2];
    u8 f1a4[0x214 - 0x1a4];
    s32 f214;
    u8 pad218[0x22c - 0x218];
    s32 f22c;
};

struct UnkStruct_02021d04 {
    void *vt;
    u8 pad4[4];
    u32 f8;
    u8 padc[0x1fc];
    u32 f208;
    u32 f20c;
    u8 f210;
    u8 f211;
    u8 f212;
};

struct UnkStruct_0202156c {
    u8 pad0[8];
    u8 *f8;
    u8 padc[0x206];
    u8 f212;
};

struct UnkStruct_02021420 {
    u8 pad0[8];
    u8 *f8;
    u8 padc[0x1fc];
    s32 f208;
    u32 f20c;
    u8 f210;
};

struct UnkStruct_020215d0 {
    u8 pad0[8];
    u8 *f8;
};

struct UnkStruct_020216f4 {
    void *vt;
    u8 pad4[4];
    u32 f8;
    u8 padc[0x1fc];
    u32 f208;
    u32 f20c;
    u8 f210;
    u8 f211;
    u8 f212;
};

struct UnkStruct_02021cd4 {
    u8 pad0[8];
    u8 *f8;
};

struct UnkStruct_02021b24 {
    void *vt;
    u8 pad4[4];
    u32 f8;
    u8 padc[0x1fc];
    u32 f208;
    u32 f20c;
    u8 f210;
    u8 f211;
    u8 f212;
};

struct UnkObj_020242f0 {
    u8 pad0[8];
    u8 *f8;
    u8 padc[4];
    s32 f10[4];
    s32 f20;
    s32 f24[4];
};

struct UnkStruct_020247d0 { u8 pad[0x10]; s32 f10[5]; s32 f24[1]; };

struct UnkPair_02023e60 {
    u8 a;
    u8 b;
};

struct UnkObj_02023e60 {
    u8 pad0[8];
    u8 *f8;
    s32 fc;
    s32 f10;
};

struct UnkStruct_02024140 { u8 pad[8]; u8 *f8; u32 fc; };

struct UnkA_020241e8 {
    u8 pad0[0x3c];
    u8 f3c_0 : 1;
};

struct UnkObj_020241e8 {
    u8 pad0[8];
    u8 *f8;
    s32 fc;
};

struct UnkStruct_020241c8 { u8 pad[0x3c]; u8 b0 : 1; };

struct UnkStruct_02023aa8 { u8 pad[8]; u8 *f8; };

struct UnkPair_02023b04 { u8 a; u8 b; };

struct UnkStruct_02023b04 { u8 pad[8]; u8 *f8; u8 fc; };

struct Src_02023df0 {
    u8 pad0[0x38];
    u32 b0 : 14;
    u32 b14 : 1;
    u32 b15 : 17;
    u8 f3c_0 : 1;
    u8 f3c_1 : 1;
    u8 f3c_2 : 4;
    u8 f3c_6 : 2;
};

struct UnkStruct_02023b90 { u8 pad[8]; u8 *f8; };

struct UnkStruct_Bits3c {
    u8 pad0[0x38];
    u32 x0 : 14;
    u32 b14 : 1;
    u32 x15 : 17;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 c : 4;
};

struct UnkPair_020209f8 {
    u8 a;
    u8 b;
};

struct UnkPair_02020ba0 {
    u8 a;
    u8 b;
};

struct UnkStruct_020208e0 {
    u8 *f0;
    u32 vals[1];
};

#ifdef __cplusplus
extern "C" {
#endif

extern UnkPair_02023b04 kNetRaceCounterFlags;
extern UnkPair_02023e60 kNetEliminatorCounterFlags;
extern UnkPair_02020ba0 kTimeTrialCounterFlags;
extern UnkPair_020209f8 kRaceCounterFlags;
extern u32 kRivalColumnKeys[];
extern u8 data_021046f8[];
extern Param_02022344 data_02104fa8;
extern KeyValue kMissionModeKeys[];
extern KeyValue data_0210512c[];
extern u8 MissionHitContestMode_vtable[];
extern u8 MissionEliminatorMode_vtable[];
extern u8 MissionBattleMode_vtable[];
extern u8 MissionAirTargetMode_vtable[];
extern u8 MissionAvoidMode_vtable[];
extern u8 MissionRaceMode_vtable[];
extern u8 MissionCollectMode_vtable[];
extern u8 MissionDriftMode_vtable[];
extern u8 MissionMode_vtable[];
extern u8 MissionGatesMode_vtable[];
extern u8 MissionTimedGatesMode_vtable[];
extern u8 NetBattleMode_vtable[];
extern u8 NetEliminatorMode_vtable[];
extern u8 NetMode_vtable[];
extern KeyValue kPickupKeys[];
extern KeyValue data_02105ad0[];
extern KeyValue kCharacterKeys[];
extern KeyValue data_02105b68[];
extern KeyValue kTrackKeys[];
extern KeyValue data_02105c10[];
extern char data_02105cec[];
extern char data_02105cf8[];
extern char data_02105d00[];
extern char data_02105d0c[];
extern u8 data_02105d20[];
extern HudWinStars *gHudWinStars;
extern u32 sMissionEndMarkerTypeHashGuard;
extern NameHash sMissionEndMarkerTypeHash;
extern s32 sCrashPenalty;
extern Random gRandom;
extern GameData *gGameData;
extern Race *gRace;
extern Racer *gRacers[];

void TimeTrialMode_OnTimeOut(void);
void GameMode_UpdateTimeWarning(u8 *p0);
void GameMode_EstimateAiFinishTimes(void *unused, void *arg);
void RaceMode_Init(RaceMode *p);
void RaceMode_Update(UnkObj_02020a64 *o);
void RaceMode_UpdateFinished(void);
void RaceMode_OnTimeOut(void);
void TimeTrialMode_Init(TimeTrialMode *p);
void TimeTrialMode_Update(void);
void TimeTrialMode_UpdateFinished(TimeTrialMode *o);
void GateList_Reset(GateList *p);
void GateList_Add(GateList *p, UnkObj_02020f0c *obj);
s32 GateList_FindTouched(GateList *p, void *arg);
BOOL GateList_IsTouching(void *unused, UnkObj_02020fd0 *b, UnkObj_02020fd0 *a);
void GateList_SetPassed(u8 *p0, s32 p1);
s32 GateList_Update(GateList *p, void *arg);
s32 MissionMode_ctor(u8 *p0);
void MissionMode_Init(MissionMode *p);
void MissionMode_Start(void);
void MissionMode_Update(UnkStruct_020212ec *p);
void MissionMode_DrawDebugText(s32 p0);
void MissionMode_UpdateFinished(u8 *p0);
void MissionMode_OnTimeOut(void);
void MissionMode_FinishAllRacers(void);
s32 MissionMode_UpdateCrashPenalty(UnkStruct_02021420 *p);
s32 MissionMode_GetStarsForScore(void *unused, s32 v);
void MissionMode_ShowTimeOutMessage(u8 *p0);
u8 *MissionMode_FindRacerByPosition(void *unused, s32 id);
void MissionMode_ResetScore(u8 *p0);
void MissionMode_SetFailed(s32 p0);
void MissionMode_StoreResult(UnkStruct_0202156c *p);
void MissionMode_UpdateStars(UnkStruct_020215d0 *p, u8 flag);
void MissionMode_DrawDebugTimer(void);
void MissionMode_unk_02021674(void);
void MissionMode_unk_02021678(void);
void MissionMode_unk_0202167c(void);
void MissionMode_FinaliseScore(s32 p0);
void MissionMode_DrawFinishedDebugText(s32 p0);
void MissionMode_OnQuit(s32 p0);
UnkStruct_020216f4 *MissionRaceMode_ctor(UnkStruct_020216f4 *p);
void MissionRaceMode_Init(s32 p0);
void MissionRaceMode_Update(UnkObj_0202173c *o);
void MissionRaceMode_UpdateFinished(UnkStruct_02021814 *p);
void MissionRaceMode_DrawDebugText(s32 p0);
void MissionRaceMode_FinaliseScore(u8 *p0);
void MissionRaceMode_DrawFinishedDebugText(s32 p0);
UnkStruct_020218c4 *MissionEliminatorMode_ctor(UnkStruct_020218c4 *p);
void MissionEliminatorMode_Init(s32 p0);
void MissionEliminatorMode_Update(UnkObj_0202192c *o);
void MissionEliminatorMode_UpdateFinished(UnkStruct_02021a04 *p);
void MissionEliminatorMode_FinaliseScore(u8 *p0);
void MissionEliminatorMode_DrawDebugText(s32 p0);
void MissionEliminatorMode_DrawFinishedDebugText(u8 *p0);
void MissionEliminatorMode_OnTimeOut(UnkStruct_02021a6c *p);
UnkStruct_02021b24 *MissionTimedGatesMode_ctor(UnkStruct_02021b24 *p);
void MissionTimedGatesMode_Init(s32 p0);
void MissionTimedGatesMode_Update(UnkObj_02021b98 *o);
void MissionTimedGatesMode_UpdateFinished(UnkStruct_02021c90 *p);
void MissionTimedGatesMode_DrawDebugText(s32 p0);
void MissionTimedGatesMode_FinaliseScore(void);
void MissionTimedGatesMode_DrawFinishedDebugText(void);
void MissionTimedGatesMode_OnTimeOut(UnkStruct_02021cd4 *p);
UnkStruct_02021d04 *MissionGatesMode_ctor(UnkStruct_02021d04 *p);
void MissionGatesMode_Init(MissionGatesMode *p);
void MissionGatesMode_Start(u8 *o);
void MissionGatesMode_Update(Game_02021eec *o);
void MissionGatesMode_UpdateFinished(UnkStruct_020220bc *p);
void MissionGatesMode_DrawDebugText(void *p);
void MissionGatesMode_FinaliseScore(void);
void MissionGatesMode_DrawFinishedDebugText(void);
void MissionGatesMode_OnTimeOut(UnkStruct_02022114 *p);
void MissionGatesMode_UpdateObjective(UnkObj_02022144 *o, s32 n);
s32 MissionGatesMode_GetObjectiveForNode(MissionGatesMode *p, s32 idx);
UnkStruct_020222d8 *MissionDriftMode_ctor(UnkStruct_020222d8 *p);
void MissionDriftMode_Init(s32 p0);
void MissionDriftMode_Update(Game_02022344 *o);
void MissionDriftMode_UpdateFinished(VCls *p);
void MissionDriftMode_DrawDebugText(s32 p0);
void MissionDriftMode_FinaliseScore(void);
void MissionDriftMode_DrawFinishedDebugText(s32 p0);
void MissionDriftMode_OnTimeOut(u8 *p0);
void MissionDriftMode_OnWallHit(u8 *p0, s32 p1);
void MissionDriftMode_OnRacerCollision(u8 *p0, s32 p1);
void MissionDriftMode_OnRacerRespawned(u8 *p0, s32 p1);
s32 MissionCollectMode_ctor(u8 *p0);
void MissionCollectMode_Init(s32 p0);
void MissionCollectMode_Update(UnkObj_02022630 *o);
void MissionCollectMode_UpdateFinished(VCls *p);
void MissionCollectMode_DrawDebugText(s32 p0);
void MissionCollectMode_FinaliseScore(void);
void MissionCollectMode_DrawFinishedDebugText(u8 *p0);
void MissionCollectMode_OnCollectibleCreated(s32 p0);
void MissionCollectMode_OnCollectibleCollected(s32 p0);
s32 MissionCollectMode_OnTrapHitRacer(void);
void MissionCollectMode_OnRacerCollision(void);
void MissionCollectMode_OnTimeOut(u8 *p0);
s32 MissionAvoidMode_ctor(u8 *p0);
void MissionAvoidMode_Init(MissionAvoidMode *p);
void MissionAvoidMode_Update(UnkClass_02022850 *p);
void MissionAvoidMode_UpdateFinished(VCls *p);
void MissionAvoidMode_DrawDebugText(s32 p0);
void MissionAvoidMode_FinaliseScore(void);
void MissionAvoidMode_DrawFinishedDebugText(s32 p0);
s32 MissionAvoidMode_OnTrapHitRacer(MissionAvoidMode *p, u32 a);
void MissionAvoidMode_OnTimeOut(u8 *p0);
u8 *MissionAirTargetMode_ctor(u8 *p0);
u8 *MissionAirTargetMode_dtor(u8 *p);
u8 *MissionAirTargetMode_deletingDtor(u8 *p);
void MissionAirTargetMode_Init(s32 p0);
void MissionAirTargetMode_Start(UnkClass_02022b34 *p);
void MissionAirTargetMode_Update(UnkObj_02022bb4 *o);
void MissionAirTargetMode_UpdateFinished(VCls *p);
void MissionAirTargetMode_DrawDebugText(s32 p0);
void MissionAirTargetMode_FinaliseScore(void);
void MissionAirTargetMode_DrawFinishedDebugText(s32 p0);
void MissionAirTargetMode_OnTimeOut(u8 *p0);
void MissionAirTargetMode_AdvanceTargets(UnkStruct_02022d3c_MissionAirTargetMode_AdvanceTargets *o, u8 reset);
s32 MissionBattleMode_ctor(u8 *p0);
void MissionBattleMode_Init(UnkStruct_02022f50 *p);
void MissionBattleMode_Update(UnkObj_02023010 *o);
void MissionBattleMode_UpdateFinished(VCls *p);
void MissionBattleMode_DrawDebugText(s32 p0);
void MissionBattleMode_FinaliseScore(void);
void MissionBattleMode_DrawFinishedDebugText(void);
BOOL MissionBattleMode_OnProjectileHit(UnkObj_02023170 *o, u8 *e, UnkX_02023170 *x);
void MissionBattleMode_OnRacerCollision(void);
void MissionBattleMode_GiveMineToRacerAhead(UnkObj_02023270 *o);
void MissionBattleMode_OnTimeOut(u8 *p0);
s32 MissionHitContestMode_ctor(u8 *p0);
void MissionHitContestMode_Init(u8 *p);
void MissionHitContestMode_Update(UnkClass_02023438 *p);
void MissionHitContestMode_UpdateFinished(VCls *p);
void MissionHitContestMode_DrawDebugText(s32 p0);
void MissionHitContestMode_FinaliseScore(void);
void MissionHitContestMode_DrawFinishedDebugText(u8 *p0);
void MissionHitContestMode_OnTrapCreated(s32 p0);
void MissionHitContestMode_OnTrapHitByProtectedRacer(u8 *p0, s32 p1, s32 p2);
void MissionHitContestMode_OnTrapHitByProjectile(MissionHitContestMode *p, s32 a, u8 *b);
void MissionHitContestMode_OnTimeOut(u8 *p0);
void RaceSetup_LoadMission(void *p0);
void NetMode_ctor(u8 *p0);
void NetMode_Init(u8 **p);
void NetMode_Update(UnkClass_020239f0 *p);
void NetMode_DrawDebugText(void);
void NetMode_StorePositions(void);
void NetMode_UpdateFinished(VCls *p);
void NetMode_OnTimeOut(UnkStruct_02023aa8 *p);
void NetMode_FinaliseScore(void);
void NetMode_DrawFinishedDebugText(void);
void NetRaceMode_Init(UnkStruct_02023b04 *p);
void NetRaceMode_Update(UnkStruct_02023b90 *p);
void NetRaceMode_UpdateFinished(VCls *p);
void NetRaceMode_OnTimeOut(void);
void NetRaceMode_WriteRacerState(void *p0, UnkStruct_Bits3c *p1, u8 *e);
void NetRaceMode_ReadRacerState(void *unused, Src_02023df0 *s, Racer *p);
s32 NetEliminatorMode_ctor(u8 *p0);
void NetEliminatorMode_Init(UnkObj_02023e60 *o);
void NetEliminatorMode_Update(UnkObj_02023f34 *o);
void NetEliminatorMode_EliminateDisconnectedRacers(void);
void NetEliminatorMode_UpdateFinished(UnkClass_020240c4 *p);
void NetEliminatorMode_DrawDebugText(void);
void NetEliminatorMode_FinaliseScore(void);
void NetEliminatorMode_OnTimeOut(UnkStruct_02024140 *p);
void NetEliminatorMode_WriteRacerState(void *p0, UnkStruct_020241c8 *p1, u8 *p2);
void NetEliminatorMode_ReadRacerState(UnkObj_020241e8 *o, UnkA_020241e8 *a, u8 *e);
void NetEliminatorMode_OnNetRacerFinished(u8 *p0, s32 p1, u8 *p2);
s32 NetBattleMode_ctor(u8 *p0);
void NetBattleMode_Init(UnkObj_020242f0 *o);
void NetBattleMode_EliminateDisconnectedRacers(NetBattleMode *p);
void NetBattleMode_Update(UnkObj_02024470 *o);
void NetBattleMode_UpdateFinished(UnkClass_02024568 *p);
void NetBattleMode_DrawDebugText(void);
void NetBattleMode_DrawFinishedDebugText(void);
void NetBattleMode_OnRacerRespawned(NetBattleMode *p, u8 *e);
void NetBattleMode_unk_02024658(NetBattleMode *p, u8 *e);
s32 NetBattleMode_OnProjectileHit(NetBattleMode *p, u8 *e, u8 *q);
void NetBattleMode_OnRacerCollision(NetBattleMode *p, u8 *e);
void NetBattleMode_SortRanking(UnkStruct_020247d0 *p);
void NetBattleMode_WriteRacerState(s32 p0, s32 p1, s32 p2);
void NetBattleMode_ReadRacerState(NetBattleMode *p, u8 *q, u8 *e);
void NetBattleMode_OnNetRacerFinished(s32 p0, s32 p1, u8 *p2);
void GameMode_OnTrapHitByProjectile(void);
void GameMode_OnTrapHitByProtectedRacer(void);
s32 GameMode_OnTrapHitRacer(void);
void GameMode_OnTrapCreated(void);
void GameMode_OnWallHit(void);
void GameMode_OnLapCompleted(void);
void GameMode_unk_02024954(void);
void GameMode_unk_02024958(void);
void GameMode_unk_0202495c(void);
void GameMode_Start(void);
void GameMode_PreInit(void);
void GameMode_unk_02024968(void);
void GameMode_OnRacerRespawned(void);
void GameMode_OnRacerCollision(void);
void GameMode_OnNetRacerFinished(void);
void MissionMode_AddGate(s32 p0, s32 p1);
void RaceMode_dtor(void);
s32 RaceMode_deletingDtor(s32 p0);
void TimeTrialMode_dtor(void);
s32 TimeTrialMode_deletingDtor(s32 p0);
void MissionMode_dtor(void);
s32 MissionMode_deletingDtor(s32 p0);
void MissionRaceMode_dtor(void);
s32 MissionRaceMode_deletingDtor(s32 p0);
void MissionEliminatorMode_dtor(void);
s32 MissionEliminatorMode_deletingDtor(s32 p0);
void MissionTimedGatesMode_dtor(void);
s32 MissionTimedGatesMode_deletingDtor(s32 p0);
void MissionGatesMode_dtor(void);
s32 MissionGatesMode_deletingDtor(s32 p0);
void MissionDriftMode_dtor(void);
s32 MissionDriftMode_deletingDtor(s32 p0);
void MissionCollectMode_dtor(void);
s32 MissionCollectMode_deletingDtor(s32 p0);
void MissionAvoidMode_dtor(void);
s32 MissionAvoidMode_deletingDtor(s32 p0);
void MissionBattleMode_dtor(void);
s32 MissionBattleMode_deletingDtor(s32 p0);
void MissionHitContestMode_dtor(void);
s32 MissionHitContestMode_deletingDtor(s32 p0);
void NetMode_dtor(void);
s32 NetMode_deletingDtor(s32 p0);
void NetRaceMode_dtor(void);
s32 NetRaceMode_deletingDtor(s32 p0);
void NetEliminatorMode_dtor(void);
s32 NetEliminatorMode_deletingDtor(s32 p0);
void NetBattleMode_dtor(void);
s32 NetBattleMode_deletingDtor(s32 p0);
void __sinit_GameMode_cpp(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_RACE_GAMEMODE_H */
