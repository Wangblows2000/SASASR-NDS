#ifndef GAME_RESULTS_RACERESULTS_H
#define GAME_RESULTS_RACERESULTS_H

#include <nitro/types.h>
#include "base.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef union MtxFx33 MtxFx33;
typedef struct RaceResults RaceResults;
typedef struct RacerAnimator RacerAnimator;
typedef union RacerNetModeState RacerNetModeState;
typedef struct RacerNetState RacerNetState;
typedef struct Racer_CameraFields Racer_CameraFields;
typedef struct ResultEntry ResultEntry;
typedef struct ResultList ResultList;
typedef struct UnkBlob_020208a0 UnkBlob_020208a0;
typedef struct UnkEntry_0201fb08 UnkEntry_0201fb08;
typedef struct UnkEntry_0201fb68 UnkEntry_0201fb68;
typedef struct UnkEntry_0201fbb8 UnkEntry_0201fbb8;
typedef struct UnkEntry_0201fc08 UnkEntry_0201fc08;
typedef struct UnkGroup_0201fc08 UnkGroup_0201fc08;
typedef struct UnkList_0201fb08 UnkList_0201fb08;
typedef struct UnkList_0201fb68 UnkList_0201fb68;
typedef struct UnkObj_020200d4_RaceResults_AccumulateRace UnkObj_020200d4_RaceResults_AccumulateRace;
typedef struct UnkSlot_0201f754 UnkSlot_0201f754;
typedef struct UnkSlots_0201f754 UnkSlots_0201f754;
typedef struct UnkStruct_0201fbb8 UnkStruct_0201fbb8;
typedef struct UnkStruct_0201fc08_RaceResults_GetCupBonus UnkStruct_0201fc08_RaceResults_GetCupBonus;
typedef struct UnkStruct_0201fc08_RaceResults_ctor UnkStruct_0201fc08_RaceResults_ctor;
typedef struct UnkStruct_02020020 UnkStruct_02020020;
typedef struct UnkStruct_0202069c_RaceResults_NextRace UnkStruct_0202069c_RaceResults_NextRace;
typedef struct VecFx32 VecFx32;
typedef struct WinSlot WinSlot;

typedef enum RaceResultKey {
    RESULT_RACER_NAME = 2388476545,
    RESULT_RACER_CHARACTER = 2326332706,
    RESULT_RACER_WINS = 3298746890,
    RESULT_CURRENT_RACER_POSITION = 2479413724,
    RESULT_OVERALL_RACER_POSITION = 653074026,
    RESULT_RACER_WINS_POSITION = 1444936289,
    RESULT_CURRENT_RACER_POINTS = 3473364726,
    RESULT_OVERALL_RACER_POINTS = 3071972520,
    RESULT_NUM_RACERS = 3711033191,
    RESULT_GP_CUP = 4026689227,
    RESULT_GP_DIFFICULTY = 2938631399,
    RESULT_CURRENT_RACER_TIME = 2428531832,
    RESULT_DISTANCE = 4014498848,
    RESULT_RIVAL_BONUS = 1649284687,
    RESULT_GRAND_PRIX_POINTS = 1705210194,
    RESULT_RACER_FINISHED = 1343675078,
    RESULT_RACER_QUIT = 3665422682,
    RESULT_RESET_GRAND_PRIX = 4157639641,
    RESULT_unk_323e5b64 = 842947428,
    RESULT_unk_9c07b10a = 2617749770,
    RESULT_unk_d90810f4 = 3641184500,
    RESULT_unk_37e32d60 = 937635168
} RaceResultKey;

struct WinSlot {
    /* 000 */ u32 netPlayer;  /* +0 -1 = free */
    /* 004 */ u32 wins;  /* online races won in this lobby */
};

struct ResultEntry {
    /* 000 */ s32 character;  /* Racer+83c */
    /* 004 */ u32 time;  /* Racer+aa8 */
    /* 008 */ u32 rank;  /* zero based */
    /* 00c */ u32 points;  /* race points, or the sum in the standings */
    /* 010 */ u8 isFinished;  /* second argument of Racer_FinishRace; 0 = the result does not count as finished */
    /* 011 */ char name [11];  /* at most 10 characters and 0 */
    /* 01c */ s32 netPlayer;  /* +1c -1 = none */
};

struct ResultList {
    /* 000 */ u32 count;  /* at most 6 */
    /* 004 */ ResultEntry entries[6];
};

struct RaceResults {
    /* 000 */ WinSlot winSlots[4];
    /* 020 */ u8 winsEnabled;  /* checked by the remove functions */
    /* 021 */ u8 pad_21[0x3];
    /* 024 */ ResultList current;  /* race just finished */
    /* 0e8 */ ResultList previous;  /* copy of current */
    /* 1ac */ ResultList standings;  /* sum over the races */
    /* 270 */ ResultList previousStandings;  /* standings before this race */
    /* 334 */ s32 grandPrixDifficulty;  /* script key "Result_GPDifficulty" */
    /* 338 */ u32 raceCount;  /* 4 = Grand Prix */
    /* 33c */ u32 raceIndex;  /* 0..3 */
    /* 340 */ u32 cup;  /* 0..5 */
    /* 344 */ s32 distance;  /* sum of the distance of the local racer, integer part */
    /* 348 */ u32 rivalsBeaten;
    /* 34c */ u8 isWfcMode;  /* set by the menu scripts (seg16); an online win then gives challenge 19 */
    /* 34d */ u8 isWfcFriendMode;  /* (seg16) */
    /* 34e */ u8 hasNetError;  /* set by NetErrorMenu_Update (seg16) */
    /* 34f */ u8 pad_34f[0x1];
    /* 350 */ u16 opponentName[10];  /* other player of a local multiplayer game */
    /* 364 */ u16 opponentNameEnd;  /* always 0 */
};

union RacerNetModeState {
    /* 000 */ struct { u8 isFinished : 1; u8 hasNotPassed : 1; u8 completedLaps : 4; } race;  /* hasNotPassed = !Racer.hasPassed (+acd) */
    /* 000 */ struct { u8 isEliminated : 1; } eliminator;
    /* 000 */ u8 health;  /* battle */
};

struct RacerNetState {
    /* 000 */ s32 time;
    /* 004 */ VecFx32 pos;
    /* 010 */ VecFx32 velocity;
    /* 01c */ VecFx32 acceleration;
    /* 028 */ u16 quaternion[4];
    /* 030 */ s32 animFrame;
    /* 034 */ u32 pickupKind : 5;  /* 3f = no shot */
    /* 034 */ u32 holdTime : 6;
    /* 034 */ u32 pickupCount : 2;
    /* 034 */ u32 shotAge : 5;
    /* 034 */ u32 target0 : 2;
    /* 034 */ u32 target1 : 2;
    /* 034 */ u32 target2 : 2;
    /* 034 */ u32 animation : 5;
    /* 034 */ u32 onGround : 1;
    /* 034 */ u32 drifting : 1;
    /* 034 */ u32 accelerate : 1;
    /* 038 */ u32 driftCharge : 9;
    /* 038 */ u32 brake : 1;
    /* 038 */ u32 reversing : 1;
    /* 038 */ u32 fireBackwards : 1;
    /* 038 */ u32 boosting : 1;
    /* 038 */ u32 initialBoost : 1;
    /* 038 */ u32 respawned : 1;
};

struct Racer_CameraFields {
    /* 000 */ u8 pad_0[0xd8];
    /* 0d8 */ MtxFx33 bodyRot;  /* Vehicle: orientation of the physics body */
    /* 0fc */ u8 pad_fc[0x24];
    /* 120 */ u8 onGround;  /* Vehicle */
    /* 121 */ u8 pad_121[0x643];
    /* 764 */ RacerAnimator *animator;  /* +114 AllStarAnimState */
    /* 768 */ u8 pad_768[0xac];
    /* 814 */ s32 state;  /* RacerState: 0 normal, 1 initial boost, 2 boost, 3 flip-out, 4 follow path */
    /* 818 */ u8 pad_818[0x24];
    /* 83c */ s32 character;
    /* 840 */ u8 pad_840[0x1a];
    /* 85a */ u8 isDrifting;
    /* 85b */ u8 pad_85b[0xb];
    /* 866 */ u8 lookBehind;
    /* 867 */ u8 pad_867[0x55];
    /* 8bc */ fx32 postDriftBlend;  /* 1.0 while drifting, then falls to 0 */
    /* 8c0 */ u8 pad_8c0[0x4];
    /* 8c4 */ fx32 speed;  /* length of velocity */
    /* 8c8 */ fx32 turnRate;  /* radians per frame */
    /* 8cc */ fx32 driftTurnRate;  /* added to turnRate */
    /* 8d0 */ u8 pad_8d0[0x38];
    /* 908 */ s32 spinOutTimer;  /* 30; controls are ignored while not 0 */
    /* 90c */ u8 pad_90c[0x14];
    /* 920 */ s32 initialBoostTimer;  /* 30 at the start of state 1 */
    /* 924 */ u8 pad_924[0x30];
    /* 954 */ s32 flippedViewTimer;  /* 300 after a hit by the Tails all-star */
    /* 958 */ s32 allStarTimer;  /* 600 or 900 at the start of the all-star move */
    /* 95c */ u8 pad_95c[0x80];
    /* 9dc */ MtxFx33 visualRot;  /* drawn orientation, copied to Entity::rotation each frame */
    /* a00 */ u8 pad_a00[0x60];
    /* a60 */ VecFx32 velocity;
    /* a6c */ u8 pad_a6c[0xc];
    /* a78 */ u8 isReversing;  /* velocity against the forward axis */
    /* a79 */ u8 pad_a79[0xd7];
    /* b50 */ s32 pathNode;
    /* b54 */ u8 pad_b54[0x8];
    /* b5c */ fx32 lateralOffset;  /* > 0 mirrors the orbit sweep */
    /* b60 */ u8 pad_b60[0x1];
    /* b61 */ u8 useSurfaceGravity;
};

struct UnkSlot_0201f754 {
    u32 id;
    u32 val;
};

struct UnkSlots_0201f754 {
    UnkSlot_0201f754 slot[4];
    u8 enabled;
};

struct UnkStruct_0201fc08_RaceResults_GetCupBonus {
    UnkSlots_0201f754 slots;
    ResultList g[4];
    u32 f334;
    u32 f338;
    u32 f33c;
    u32 f340;
    u32 f344;
    u32 f348;
    u8 f34c;
    u8 f34d;
    u8 f34e;
};

struct UnkBlob_020208a0 {
    u8 b[0x14];
};

/* Layout used by RaceResults_ctor / RaceResults_Reset / RaceResults_NextRace. */
struct UnkEntry_0201fc08 {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u8 f10;
    u8 f11[11];
    s32 f1c;
};

struct UnkGroup_0201fc08 {
    u32 f0;
    UnkEntry_0201fc08 e[6];
};

struct UnkStruct_0201fc08_RaceResults_ctor {
    UnkSlots_0201f754 slots;
    UnkGroup_0201fc08 g[4];
    u32 f334;
    u32 f338;
    u32 f33c;
    u32 f340;
    u32 f344;
    u32 f348;
    u8 f34c;
    u8 f34d;
    u8 f34e;
};

struct UnkEntry_0201fb68 {
    u32 key;
    volatile u32 rank;
    u8 pad8[0x18];
};

struct UnkList_0201fb68 {
    u32 count;
    u8 pad4[4];
    UnkEntry_0201fb68 e[1];
};

struct UnkEntry_0201fbb8 {
    u32 key;
    volatile u32 rank;
    u32 key2;
    u8 padc[0x14];
};

struct UnkStruct_0201fbb8 {
    u32 count;
    u8 pad4[4];
    UnkEntry_0201fbb8 tab[1];
};

struct UnkEntry_0201fb08 {
    u32 key;
    volatile u32 rank;
    u8 pad8[0x18];
};

struct UnkList_0201fb08 {
    u32 count;
    u8 pad4[4];
    UnkEntry_0201fb08 e[1];
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 kRacePoints[][6];
extern u8 data_02104fa0[];
extern char data_02104fa4[];

u8 RaceResults_GetPointsForRank(u32 a, u32 b);
BOOL RaceResults_AddWinPlayer(RaceResults *p, u32 id);
BOOL RaceResults_RemoveWinPlayer(RaceResults *p, u32 id);
u32 RaceResults_GetWins(RaceResults *p, u32 id);
BOOL RaceResults_SetWins(RaceResults *p, u32 id, u32 val);
s32 RaceResults_GetWinRank(RaceResults *p, u32 id);
BOOL RaceResults_AddWin(RaceResults *p, u32 id);
void RaceResults_ClearWinPlayers(RaceResults *p);
void RaceResults_RemoveInactiveWinPlayers(RaceResults *p);
void ResultEntry_SetName(u8 *p0, u8 *p1);
void ResultList_SetPoints(u8 *p0, s32 p1, s32 p2);
void ResultList_SetFinished(u8 *p0, s32 p1, s32 p2);
s32 ResultList_GetCount(u8 *p0);
s32 ResultList_GetCharacter(u8 *p0, s32 p1);
s32 ResultList_GetRank(u8 *p0, s32 p1);
s32 ResultList_GetTime(u8 *p0, s32 p1);
s32 ResultList_GetPoints(u8 *p0, s32 p1);
s32 ResultList_IsFinished(u8 *p0, s32 p1);
s32 ResultList_GetName(u8 *p0, s32 p1);
s32 ResultList_GetNetPlayer(u8 *p0, s32 p1);
u32 ResultList_GetWins(u8 *p, s32 idx);
void ResultList_RankByShortestTime(UnkList_0201fb08 *p);
void ResultList_RankByLongestTime(UnkList_0201fb68 *p);
void ResultList_RankByPoints(UnkStruct_0201fbb8 *p);
void RaceResults_ctor(UnkStruct_0201fc08_RaceResults_ctor *p);
void RaceResults_SetupRacers(void *unused, u32 n);
void RaceResults_StoreRace(u8 *p, u8 arg);
void RaceResults_Reset(UnkStruct_02020020 *p);
u32 RaceResults_AccumulateRace(UnkObj_020200d4_RaceResults_AccumulateRace *o, BOOL arg);
u32 RaceResults_NextRace(UnkStruct_0202069c_RaceResults_NextRace *p);
void RaceResults_SetCup(s32 p0, s32 p1);
s32 RaceResults_GetCup(s32 p0);
s32 RaceResults_GetRaceIndex(s32 p0);
s32 RaceResults_GetCurrent(s32 p0);
s32 RaceResults_GetPrevious(s32 p0);
s32 RaceResults_GetStandingChange(s32 p0, s32 p1);
s32 RaceResults_GetStandingRank(s32 p0, s32 p1);
void RaceResults_GetStandingWinRank(s32 p0, s32 p1);
s32 RaceResults_GetStandingPoints(s32 p0, s32 p1);
s32 RaceResults_GetStandingCharacter(s32 p0, s32 p1);
s32 RaceResults_GetStandingCount(s32 p0);
s32 RaceResults_IsGrandPrix(s32 p0);
s32 RaceResults_GetDistance(s32 p0);
s32 RaceResults_GetRivalsBeaten(s32 p0);
u32 RaceResults_GetCupBonus(UnkStruct_0201fc08_RaceResults_GetCupBonus *p);
void RaceResults_SetOpponentName(RaceResults *p, UnkBlob_020208a0 *src);
s32 RaceResults_GetOpponentName(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* GAME_RESULTS_RACERESULTS_H */
