#ifndef GAME_MISSION_MISSIONTUTORIALMODE_H
#define GAME_MISSION_MISSIONTUTORIALMODE_H

#include <nitro/types.h>
#include "base.h"
#include "game/HUD/MinimapItem.h"
#include "game/Race/GameMode.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct MinimapItem MinimapItem;
typedef struct MissionAirTargetMode MissionAirTargetMode;
typedef struct MissionBattleMode MissionBattleMode;
typedef struct MissionCollectMode MissionCollectMode;
typedef struct MissionDriftMode MissionDriftMode;
typedef struct MissionMode MissionMode;
typedef struct MissionTimedGatesMode MissionTimedGatesMode;
typedef struct MissionTutorialMode MissionTutorialMode;
typedef struct Racer Racer;
typedef struct TutorialHud TutorialHud;
typedef struct TutorialStep TutorialStep;
typedef struct UnkStruct_02036788 UnkStruct_02036788;
typedef struct UnkStruct_02036920 UnkStruct_02036920;
typedef struct UnkStruct_020369c8 UnkStruct_020369c8;
typedef struct UnkWork_02036788 UnkWork_02036788;

#define MISSION_RANK_MAX     10
#define MISSION_UNLOCKED    0x01
#define MISSION_PASSED      0x02
#define MISSION_PLAYED      0x04
#define MISSION_RANK_SHIFT  3               /* stars 0..10 */
#define MISSION_RANK_MASK   0xf8
#define MISSION_COL_MODE          0x8df048f0  /* "Mode" */
#define MISSION_COL_RACER         0x6fdbbe8e  /* "Racer": character of the player */
#define MISSION_COL_TRACK         0xac3cafb3  /* "Track" */
#define MISSION_COL_RIVALS        0xb9e634e1  /* "Rivals": number of AI racers, default 5, at most 5 */
#define MISSION_COL_LAPS          0x75257f66  /* "Laps", default 3 */
#define MISSION_COL_TIME_LIMIT    0xf97be137  /* "TimeLimit" in seconds */
#define MISSION_COL_ITEMS_LAYER   0x912f5679  /* "ItemsLayer": entity group of the track to load, -1 = none; key found by a word search */
#define MISSION_COL_TRAPS         0x0719a231  /* "Traps": On, Off or key 26557ad1 (treated as On) */
#define MISSION_COL_PICKUPS       0xdb4e6bfc  /* "Pickups": On, Off, "InfiniteBullets" or a kPickupKeys name */
#define MISSION_COL_AI_DIFFICULTY 0x14cc8b74  /* "AIDifficulty": Easy, Medium, Hard */

struct MissionAirTargetMode {
    /* 000 */ MissionMode base;
    /* 214 */ s32 targetOrder[3];  /* MissionMode ends at 213; +c GateList gates (gates.items at +14) indices into gates.items: current, next, one after; -1 = none */
    /* 220 */ MinimapItem targetIcons[3];  /* size 14 each, type 5 (mission target), sprite "Gate", cell = place in the list */
};

struct MissionBattleMode {
    /* 000 */ MissionMode base;
    /* 214 */ s32 racersLeft;
    /* 218 */ s32 health[6];  /* by Racer+69c (grid index), start 3 */
    /* 230 */ s32 mineDelay;  /* +230 frames until an AI racer ahead gets a mine: 300 at the start, then 120..239 */
};

struct MissionCollectMode {
    /* 000 */ MissionMode base;
    /* 214 */ s32 total;
    /* 218 */ s32 remaining;
};

struct MissionDriftMode {
    /* 000 */ MissionMode base;
};

struct MissionTimedGatesMode {
    /* 000 */ MissionMode base;
};

struct MissionTutorialMode {
    /* 000 */ MissionMode base;
    /* 214 */ TutorialHud *hud;
    /* 218 */ s32 stepFrames;
    /* 21c */ s32 reminderFrames;  /* text again after 600 frames (1800 in step 8) */
    /* 220 */ s32 step;
    /* 224 */ s32 popupFrames;
    /* 228 */ u8 stepDone;
    /* 229 */ u8 popupOpen;
};

struct TutorialStep {
    /* 000 */ s32 id;
    /* 004 */ s32 next;
    /* 008 */ u32 textKeys[3];  /* by control method GameData+11d */
    /* 014 */ u32 secondTextKey;
    /* 018 */ s32 framesBeforeCheck;
    /* 01c */ s32 framesAfterDone;
    /* 020 */ u8 waitForEnd;  /* the condition must become false again (drift released) before framesAfterDone runs */
    /* 021 */ u8 pad_21[0x3];
    /* 024 */ s32 (*isDone)(Racer *);
    /* 028 */ void (*onStart)(Racer *);  /* may be NULL */
};

struct UnkWork_02036788 {
    u8 pad0[0xc6c];
    u8 f[7];
};

struct UnkStruct_02036788 {
    u8 pad0[8];
    UnkWork_02036788 *f8;
    u8 padc[0x214 - 0xc];
    TutorialHud *f214;
    s32 f218;
    s32 f21c;
    s32 f220;
    s32 f224;
    u8 f228;
    u8 f229;
};

struct UnkStruct_02036920 {
    u8 pad0[4];
    fx32 x, y, z;
    u8 pad10[0x938 - 0x10];
    s32 f938;
};

struct UnkStruct_020369c8 {
    u8 pad0[0x938];
    s32 f938;
};

#ifdef __cplusplus
extern "C" {
#endif

extern s32 kTutorialDriveSpeed;
extern u8 TutorialHud_vtable[];
extern char data_021078dc[];
extern u8 MissionTutorialMode_vtable[];
extern TutorialStep kTutorialSteps[];

s32 MissionTutorialMode_ctor(u8 *p0);
s32 MissionTutorialMode_dtor(u8 *p0);
s32 TutorialHud_deletingDtor(u8 *p0);
s32 MissionTutorialMode_deletingDtor(u8 *p0);
void MissionTutorialMode_Init(s32 p0);
void MissionTutorialMode_Start(UnkStruct_02036788 *o);
s32 TutorialStep_AlwaysDone(void);
s32 TutorialStep_NeverDone(void);
BOOL TutorialStep_IsDriving(u8 *p);
s32 TutorialStep_IsDrifting(s32 p0);
BOOL TutorialStep_HasDriftBoost1(u8 *p);
BOOL TutorialStep_HasDriftBoost2(u8 *p);
BOOL TutorialStep_HasPickup(UnkStruct_02036920 *o);
BOOL TutorialStep_HasUsedPickup(UnkStruct_020369c8 *o);
void TutorialStep_EnableDrift(s32 p0);
void TutorialStep_EnableDriftBoost1(s32 p0);
void TutorialStep_EnableDriftBoost2And3(s32 p0);
void TutorialStep_EnableItemUse(s32 p0);
void MissionTutorialMode_Update(MissionTutorialMode *o);
s32 MissionTutorialMode_IsComplete(s32 p0);
void TutorialHud_Draw(void);
s32 TutorialHud_dtor(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MISSION_MISSIONTUTORIALMODE_H */
