#ifndef GAME_MENU_SCRIPTRACE_H
#define GAME_MENU_SCRIPTRACE_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Script/ScriptVm.h"

typedef struct MissionResult MissionResult;
typedef struct RaceResults RaceResults;
typedef struct ScriptVariant ScriptVariant;
typedef struct UnkArgs_0204cc40 UnkArgs_0204cc40;
typedef struct UnkArgs_0204d150 UnkArgs_0204d150;
typedef struct UnkArgs_0204d180 UnkArgs_0204d180;
typedef struct UnkArgs_0204d254 UnkArgs_0204d254;
typedef struct UnkArgs_0204d2ac UnkArgs_0204d2ac;
typedef struct UnkArgs_0204d79c UnkArgs_0204d79c;
typedef struct UnkG_w13 UnkG_w13;
typedef struct UnkMsg_0204cf98 UnkMsg_0204cf98;
typedef struct UnkMsg_0204d150 UnkMsg_0204d150;
typedef struct UnkMsg_0204d180 UnkMsg_0204d180;
typedef struct UnkMsg_0204d1c8 UnkMsg_0204d1c8;
typedef struct UnkMsg_0204d1f8 UnkMsg_0204d1f8;
typedef struct UnkMsg_0204d254 UnkMsg_0204d254;
typedef struct UnkMsg_0204d2ac UnkMsg_0204d2ac;
typedef struct UnkMsg_0204d79c UnkMsg_0204d79c;
typedef struct UnkMsg_0204d9c8 UnkMsg_0204d9c8;
typedef struct UnkMsg_0204da00 UnkMsg_0204da00;
typedef struct UnkReq_0204cc40 UnkReq_0204cc40;
typedef struct UnkReq_0204cdc0 UnkReq_0204cdc0;
typedef struct UnkReq_0204d834 UnkReq_0204d834;
typedef struct UnkStruct_0204d98c UnkStruct_0204d98c;
typedef struct UnkStruct_0204db20 UnkStruct_0204db20;

struct UnkG_w13 {
    u8 pad[0xadc];
    u32 fadc;
    u32 fae0;
    u8 padae4[0x28];
    s32 n;
    u8 padb10[0x14];
    u32 flags[8];
    u32 vals[8];
    u32 extra[8];
};

struct UnkArgs_0204d180 { u32 f0; u32 f4; u32 f8; };

struct UnkMsg_0204d180 { u8 pad[0xc]; UnkArgs_0204d180 *fc; };

struct UnkMsg_0204d1f8 { u8 pad[0x14]; ScriptVariant f14; };

struct UnkMsg_0204d1c8 { u8 pad[0x14]; ScriptVariant f14; };

struct UnkArgs_0204d2ac { s32 f0; };

struct UnkMsg_0204d2ac { u8 pad[0xc]; UnkArgs_0204d2ac *fc; u32 f10; ScriptVariant f14; };

struct UnkMsg_0204d9c8 { u8 pad[0x14]; u8 f14[8]; };

struct UnkReq_0204d834 {
    u8 pad0[0xc];
    u32 *args;
    u8 pad10[4];
    u8 ret[8];
};

struct UnkStruct_0204d98c {
    u8 pad0[0xc];
    ScriptVariant *args;
    u8 pad10[4];
    u8 out[1];
};

typedef struct UnkReq_0204d38c_s {
    u8 pad0[0xc];
    u32 *args;
    s32 mode;
    u8 ret[8];
} UnkReq_0204d38c;

struct UnkReq_0204cdc0 {
    u8 pad0[0xc];
    u32 *args;
    s32 nargs;
    u8 ret[8];
};

struct UnkMsg_0204da00 { u8 pad[0x14]; u8 f14[8]; };

struct UnkArgs_0204d254 { u32 f0; };

struct UnkMsg_0204d254 { u8 pad[8]; u8 *f8; UnkArgs_0204d254 *fc; };

struct UnkArgs_0204d150 { u32 f0; };

struct UnkMsg_0204d150 { u8 pad[0xc]; UnkArgs_0204d150 *fc; };

struct UnkArgs_0204d79c { u32 f0; u32 f4; u32 f8; };

struct UnkMsg_0204d79c { u8 pad[0xc]; UnkArgs_0204d79c *fc; };

struct UnkArgs_0204cc40 {
    u32 key;
    s32 val;
};

struct UnkReq_0204cc40 {
    u8 pad0[0xc];
    UnkArgs_0204cc40 *args;
};

struct UnkStruct_0204db20 {
    u8 pad0[0xc];
    s32 *args;
};

struct UnkMsg_0204cf98 { u8 pad[0x14]; u8 f14[8]; };

#ifdef __cplusplus
extern "C" {
#endif

extern MissionResult *gMissionResult;
extern RaceResults *gRaceResults;
extern u8 sTrackName[];

void ScriptRace_SetSetting(void *self, UnkReq_0204cc40 *req);
void ScriptRace_GetSetting(void *self, UnkReq_0204cdc0 *req);
void ScriptRace_ResetSetup(void);
void ScriptRace_SetupRacersFromStandings(void *o, UnkMsg_0204cf98 *m);
void ScriptRace_AddRandomAiRacer(void);
void ScriptRace_EnsureSonicRacer(void);
void ScriptRace_SetLocalRacer(void *o, UnkMsg_0204d150 *m);
void ScriptRace_AddRacer(void *o, UnkMsg_0204d180 *m);
void ScriptRace_GetGrandPrixRaceCount(void *o, UnkMsg_0204d1c8 *m);
void ScriptRace_GetGrandPrixRace(void *o, UnkMsg_0204d1f8 *m);
void ScriptRace_SetGrandPrixRaceCount(s32 p0, u8 *p1);
void ScriptRace_SetGrandPrixRace(s32 p0, u8 *p1);
void ScriptRace_SetGrandPrixTracks(void *o, UnkMsg_0204d254 *m);
void ScriptRace_GetGrandPrixTrack(void *o, UnkMsg_0204d2ac *m);
void ScriptRace_SetTrack(s32 p0, u8 *p1);
void ScriptRace_SetWfcMode(s32 p0, u8 *p1);
void ScriptRace_IsWfcMode(s32 p0, s32 p1);
void ScriptRace_SetWfcFriendMode(s32 p0, u8 *p1);
void ScriptRace_IsWfcFriendMode(s32 p0, s32 p1);
void ScriptRace_GetResult(void *self, UnkReq_0204d38c *req);
void ScriptRace_SetResult(void *o, UnkMsg_0204d79c *m);
void ScriptRace_GetMissionResult(void *self, UnkReq_0204d834 *req);
void ScriptRace_LoadMission(void);
void ScriptRace_GetLocalRacerPoints(s32 p0, s32 p1);
void ScriptRace_GetPointsForRank(void *self, UnkStruct_0204d98c *c);
void ScriptRace_GetTrackName(s32 p0, s32 p1);
void ScriptRace_GetLocalCharacter(void *o, UnkMsg_0204d9c8 *m);
void ScriptRace_GetTotalTime(void *o, UnkMsg_0204da00 *m);
void ScriptRace_GetLapTime(s32 p0, u8 *p1);
void ScriptRace_GetCompletedLaps(s32 p0, s32 p1);
void ScriptRace_AddTimeTrialRecord(void);
void ScriptRace_GetTimeTrialRecordCount(s32 p0, s32 p1);
void ScriptRace_ClearTimeTrialRecordCount(void);
void ScriptRace_GetPreviousBestTotal(s32 p0, s32 p1);
void ScriptRace_GetPreviousBestLap(s32 p0, s32 p1);
void ScriptRace_RemoveInactiveWinPlayers(void);
void ScriptRace_SetWinsEnabled(void *self, UnkStruct_0204db20 *c);
void ScriptRace_GetRival(s32 p0, u8 *p1);
void ScriptRace_IsStarringMission(s32 p0, u8 *p1);
void ScriptRace_AwardMiles(void);
void ScriptRace_GetMilesRate(s32 p0, u8 *p1);
void ScriptRace_IsGrandPrix(s32 p0, s32 p1);
void ScriptRace_HasNetError(s32 p0, s32 p1);
void ScriptRace_IsStaffTimeBeaten(s32 p0, u8 *p1);
void ScriptRace_HadBeatenStaffTime(s32 p0, s32 p1);
void ScriptRace_ClearHadBeatenStaffTime(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MENU_SCRIPTRACE_H */
