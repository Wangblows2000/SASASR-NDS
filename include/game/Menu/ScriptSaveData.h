#ifndef GAME_MENU_SCRIPTSAVEDATA_H
#define GAME_MENU_SCRIPTSAVEDATA_H

#include <nitro/types.h>
#include "base.h"

typedef struct UnkArg_02052be4 UnkArg_02052be4;
typedef struct UnkArg_02053538 UnkArg_02053538;
typedef struct UnkArg_0205363c UnkArg_0205363c;
typedef struct UnkArg_0205372c UnkArg_0205372c;
typedef struct UnkPkt_02052be4 UnkPkt_02052be4;
typedef struct UnkPkt_0205363c UnkPkt_0205363c;
typedef struct UnkRankMsg_020526f0 UnkRankMsg_020526f0;
typedef struct UnkReq_02051b28 UnkReq_02051b28;
typedef struct UnkReq_02052588 UnkReq_02052588;
typedef struct UnkReq_020526f0 UnkReq_020526f0;
typedef struct UnkReq_02052740 UnkReq_02052740;
typedef struct UnkReq_02052768 UnkReq_02052768;
typedef struct UnkReq_02052790 UnkReq_02052790;
typedef struct UnkReq_020527e4 UnkReq_020527e4;
typedef struct UnkReq_0205280c UnkReq_0205280c;
typedef struct UnkReq_02052834 UnkReq_02052834;
typedef struct UnkReq_020528ac UnkReq_020528ac;
typedef struct UnkStruct_02052b4c UnkStruct_02052b4c;
typedef struct UnkStruct_w15arg UnkStruct_w15arg;

struct UnkArg_0205372c {
    u8 pad0[0xc];
    char **val;    /* 0x0c */
    s32 count;     /* 0x10 */
    u8 f14[4];     /* 0x14 */
};

struct UnkReq_020528ac {
    u8 pad[8];
    u8 *types;
    u32 *vals;
};

struct UnkPkt_0205363c {
    u32 idx;
};

struct UnkArg_0205363c {
    u8 pad0[0xc];
    UnkPkt_0205363c *pkt;
    s32 mode;
    u8 f14[4];
};

struct UnkReq_02051b28 {
    u8 pad0[0xc];
    u32 *fc;
    s32 f10;
    u8 f14[4];
};

struct UnkPkt_02052be4 {
    u32 f0;
};

struct UnkArg_02052be4 {
    u8 pad0[0xc];
    UnkPkt_02052be4 *pkt;
    s32 mode;
    u8 f14[4];
};

struct UnkArg_02053538 {
    u8 pad0[0xc];
    char **val;    /* 0x0c */
    s32 count;     /* 0x10 */
    u8 f14[4];     /* 0x14 */
};

struct UnkReq_02052834 {
    u8 pad0[0xc];
    s32 *fc;
};

struct UnkStruct_02052b4c {
    u8 pad0[0xc];
    s32 *args;
};

struct UnkReq_02052790 {
    u8 pad0[0xc];
    s32 *fc;
};

struct UnkReq_02052740 {
    u8 pad0[0xc];
    s32 *fc;
};

struct UnkReq_0205280c {
    u8 pad0[0xc];
    s32 *fc;
};

struct UnkReq_02052588 {
    u8 pad0[0xc];
    s32 *fc;
};

struct UnkRankMsg_020526f0 {
    s32 idx;
    u32 val;
};

struct UnkReq_020526f0 {
    u8 pad0[0xc];
    UnkRankMsg_020526f0 *fc;
};

struct UnkReq_02052768 {
    u8 pad0[0xc];
    s32 *fc;
};

struct UnkReq_020527e4 {
    u8 pad0[0xc];
    s32 *fc;
};

#ifdef __cplusplus
extern "C" {
#endif

extern char data_02108850[];

void ScriptSaveData_FormatFriendKey(u64 v, char *buf);
void Script_GetLicenseValue(void *unused, UnkReq_02051b28 *o);
void Script_SetLicenseName(void *unused, UnkReq_02052588 *o);
void Script_SetLicenseBadge(s32 p0, u8 *p1);
void Script_SetSegaMiles(s32 p0, u8 *p1);
void Script_SetMissionUnlocked(s32 p0, u8 *p1);
void Script_UnlockChallenge(s32 p0, u8 *p1);
void Script_SetRacerOwned(s32 p0, u8 *p1);
void Script_SetTrackOwned(s32 p0, u8 *p1);
void Script_SetMusicOwned(s32 p0, u8 *p1);
void Script_SetMissionPlayed(s32 p0, u8 *p1);
void Script_SetMissionPassed(s32 p0, u8 *p1);
void Script_unk_020526ec(void);
void Script_SetMissionRank(void *unused, UnkReq_020526f0 *o);
void Script_PreviewFxVolume(s32 p0, u8 *p1);
void Script_PreviewMusicVolume(s32 p0, u8 *p1);
void Script_SetFxVolume(void *unused, UnkReq_02052740 *o);
void Script_SetMusicVolume(void *unused, UnkReq_02052768 *o);
void Script_SetControlMethod(void *unused, UnkReq_02052790 *o);
void Script_SetRumble(s32 p0, u8 *p1);
void Script_SetRacerCount(void *unused, UnkReq_020527e4 *o);
void Script_SetLapCount(void *unused, UnkReq_0205280c *o);
void Script_SetAiDifficulty(void *unused, UnkReq_02052834 *o);
void Script_SetPickupsEnabled(s32 p0, u8 *p1);
void Script_SetTrapsEnabled(s32 p0, u8 *p1);
void Script_ApplyCheat(void *unused, UnkReq_020528ac *req);
void Script_SetCupUnlocked(s32 p0, u8 *p1);
void Script_SetCupBonusAwarded(s32 p0, UnkStruct_w15arg *p1);
void Script_AddSegaMiles(s32 p0, u8 *p1);
void Script_AddRacePoints(s32 p0, u8 *p1);
void Script_GetNextNewChallenge(s32 p0, s32 p1);
void Script_SetChallengeNew(void *self, UnkStruct_02052b4c *c);
void Script_GetCurrentRankMiles(s32 p0, UnkStruct_w15arg *p1);
void Script_GetNextRankMiles(s32 p0, UnkStruct_w15arg *p1);
void Script_GetOwnerInfo(void *unused, UnkArg_02052be4 *arg);
void Script_SetSleepDisabled(s32 p0, UnkStruct_w15arg *p1);
void Script_IsLicenseUsed(s32 p0, UnkStruct_w15arg *p1);
void Script_GetLicenseName(s32 p0, UnkStruct_w15arg *p1);
void Script_InitLicense(s32 p0, u8 *p1);
void Script_DeleteLicense(s32 p0, u8 *p1);
void Script_GetCurrentLicense(s32 p0, s32 p1);
void Script_SetCurrentLicense(s32 p0, UnkStruct_w15arg *p1);
void Script_IsLicenseSavePending(s32 p0, s32 p1);
void Script_IsWfcDataDirty(s32 p0, s32 p1);
void Script_ClearLicenseSavePending(s32 p0, s32 p1);
void Script_ClearWfcDataDirty(s32 p0, s32 p1);
void Script_SaveLicense(s32 p0, UnkStruct_w15arg *p1);
void Script_LoadLicense(s32 p0, UnkStruct_w15arg *p1);
void Script_SaveGameData(s32 p0, UnkStruct_w15arg *p1);
void Script_LoadGameData(s32 p0, UnkStruct_w15arg *p1);
void Script_UpdateSave(s32 p0, UnkStruct_w15arg *p1);
void Script_UpdateLoad(s32 p0, UnkStruct_w15arg *p1);
void Script_GetSaveResult(s32 p0, UnkStruct_w15arg *p1);
void Script_FormatSave(void);
void Script_HasSaveCardError(s32 p0, UnkStruct_w15arg *p1);
void Script_IsSaveCardCorrupt(s32 p0, UnkStruct_w15arg *p1);
void Script_IsSaveCardBusy(s32 p0, UnkStruct_w15arg *p1);
void Script_GetGhostTrack(s32 p0, s32 p1);
void Script_SetGhostTrack(s32 p0, u8 *p1);
void Script_ClearBestLap(s32 p0, u8 *p1);
void Script_HasBestLap(s32 p0, u8 *p1);
void Script_unk_020532d8(void);
void Script_GetBestLapCharacter(s32 p0, UnkStruct_w15arg *p1);
void Script_GetBestLap(s32 p0, u8 *p1);
void Script_GetBestLapLicense(s32 p0, UnkStruct_w15arg *p1);
void Script_GetBestTotal(s32 p0, u8 *p1);
void Script_GetBestTotalLicense(s32 p0, UnkStruct_w15arg *p1);
void Script_GetStaffTotal(s32 p0, u8 *p1);
void Script_SaveGhostData(s32 p0, UnkStruct_w15arg *p1);
void Script_LoadGhost(s32 p0, UnkStruct_w15arg *p1);
void Script_AttachFriendRoster(void);
void Script_IsFriendCodeValid(s32 p0, UnkArg_02053538 *p1);
void Script_IsFriendDataValid(s32 p0, UnkStruct_w15arg *p1);
void Script_GetFriendCode(void *unused, UnkArg_0205363c *arg);
void Script_AddFriendByCode(s32 p0, UnkArg_0205372c *p1);
void Script_DeleteFriend(s32 p0, u8 *p1);
void Script_ResetFriendUserData(void);
void Script_IsFriendRosterFull(s32 p0, s32 p1);
void Script_GetFriendCount(s32 p0, s32 p1);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MENU_SCRIPTSAVEDATA_H */
