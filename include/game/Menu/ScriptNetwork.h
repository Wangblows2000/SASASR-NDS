#ifndef GAME_MENU_SCRIPTNETWORK_H
#define GAME_MENU_SCRIPTNETWORK_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Resource/ParamFile.h"

typedef struct DWCRnkData DWCRnkData;
typedef struct FrontEnd FrontEnd;
typedef struct LeaderboardEntry LeaderboardEntry;
typedef struct LeaderboardRecord LeaderboardRecord;
typedef struct Leaderboards Leaderboards;
typedef struct ScriptCall ScriptCall;
typedef struct ScriptNativeLibrary ScriptNativeLibrary;
typedef struct ScriptVm ScriptVm;
typedef struct U16x3 U16x3;
typedef struct U32x3 U32x3;
typedef struct UnkArg_0204f634 UnkArg_0204f634;
typedef struct UnkArg_0204fea8 UnkArg_0204fea8;
typedef struct UnkArg_02050818 UnkArg_02050818;
typedef struct UnkArg_020508bc UnkArg_020508bc;
typedef struct UnkArg_02050a4c UnkArg_02050a4c;
typedef struct UnkArg_02050b3c UnkArg_02050b3c;
typedef struct UnkArg_02051538 UnkArg_02051538;
typedef struct UnkArg_020516d0 UnkArg_020516d0;
typedef struct UnkArg_020517d8 UnkArg_020517d8;
typedef struct UnkArgs_02050260 UnkArgs_02050260;
typedef struct UnkArgs_02050360 UnkArgs_02050360;
typedef struct UnkArgs_0205040c UnkArgs_0205040c;
typedef struct UnkMsg_0204f888 UnkMsg_0204f888;
typedef struct UnkObj_0204ec54 UnkObj_0204ec54;
typedef struct UnkObj_0204f714 UnkObj_0204f714;
typedef struct UnkObj_0204f808 UnkObj_0204f808;
typedef struct UnkOut_02050260 UnkOut_02050260;
typedef struct UnkPkt_0204f634 UnkPkt_0204f634;
typedef struct UnkPkt_02050b3c UnkPkt_02050b3c;
typedef struct UnkPkt_020516d0 UnkPkt_020516d0;
typedef struct UnkPkt_020517d8 UnkPkt_020517d8;
typedef struct UnkPlayer_w14 UnkPlayer_w14;
typedef struct UnkReq_0204fc90 UnkReq_0204fc90;
typedef struct UnkReq_02050260 UnkReq_02050260;
typedef struct UnkReq_02050360 UnkReq_02050360;
typedef struct UnkReq_0205040c UnkReq_0205040c;
typedef struct UnkReq_02050c7c UnkReq_02050c7c;
typedef struct UnkReq_02050cb8 UnkReq_02050cb8;
typedef struct UnkReq_02050d48 UnkReq_02050d48;
typedef struct UnkReq_02050d90 UnkReq_02050d90;
typedef struct UnkReq_02050dd8 UnkReq_02050dd8;
typedef struct UnkReq_02050e20 UnkReq_02050e20;
typedef struct UnkReq_02050f90 UnkReq_02050f90;
typedef struct UnkReq_02051020 UnkReq_02051020;
typedef struct UnkReq_0205110c UnkReq_0205110c;
typedef struct UnkReq_02051358 UnkReq_02051358;
typedef struct UnkReq_020513d8 UnkReq_020513d8;
typedef struct UnkReq_02051418 UnkReq_02051418;
typedef struct UnkReq_02051664 UnkReq_02051664;
typedef struct UnkReq_020519a8 UnkReq_020519a8;
typedef struct UnkReq_02051a08 UnkReq_02051a08;
typedef struct UnkReq_w14 UnkReq_w14;
typedef struct UnkStruct_0204dd98 UnkStruct_0204dd98;
typedef struct UnkStruct_0204dd98_e UnkStruct_0204dd98_e;
typedef struct UnkStruct_0204e3c0 UnkStruct_0204e3c0;
typedef struct UnkStruct_0204e510 UnkStruct_0204e510;
typedef struct UnkStruct_0204f168 UnkStruct_0204f168;

#define DEG_TO_RAD_FX32 0x47              /* pi / 180 as fx32 */
#define MATCH_MAX_PLAYERS 4
#define LEADERBOARD_PAGE_ROWS 6
#define LEADERBOARD_FRIEND_ROWS 64

typedef enum RaceSettingKey {
    RACE_SETTING_PLAYER_CHARACTER = 1371341948,
    RACE_SETTING_PLAYER_POSITION = 4168254394,
    RACE_SETTING_GIMMICKS_ALLOWED = 1322223823,
    RACE_SETTING_CURRENT_GP_CUP_INDEX = 3767926233
} RaceSettingKey;

typedef enum LeaderboardType {
    LEADERBOARD_NEAR = 0,
    LEADERBOARD_FRIENDS = 1,
    LEADERBOARD_TOP = 2,
    LEADERBOARD_TYPE_COUNT = 3
} LeaderboardType;

typedef enum LeaderboardState {
    LEADERBOARD_IDLE = 0,
    LEADERBOARD_INIT = 1,
    LEADERBOARD_CLOSING = 2,
    LEADERBOARD_PUT_SCORE = 3,
    LEADERBOARD_GET_ORDER = 4,
    LEADERBOARD_GET_SCORES = 5,
    LEADERBOARD_ERROR = 6
} LeaderboardState;

typedef enum DwcRankMode {
    DWC_RNK_GET_MODE_ORDER = 0,
    DWC_RNK_GET_MODE_TOPLIST = 1,
    DWC_RNK_GET_MODE_NEAR = 2,
    DWC_RNK_GET_MODE_FRIENDS = 3
} DwcRankMode;

struct LeaderboardEntry {
    /* 000 */ s32 character;
    /* 004 */ char rankText [11];  /* number with thousands commas */
    /* 00f */ char name [11];
    /* 01a */ char timeText [16];  /* "%d:%02d.%02d" */
    /* 02a */ u8 pad_2a[0x2];
    /* 02c */ s32 profileId;
    /* 030 */ u8 isValid;  /* checksum of the record was right; 1 after the ctor */
    /* 031 */ u8 isOwn;
    /* 032 */ u8 pad_32[0x2];
    /* 034 */ u32 lastUpdate;  /* DWCRnkData.lastupdate (public API order), sort key for equal times, largest first */
    /* 038 */ u32 time;  /* best lap in frames */
    /* 03c */ u32 rank;  /* bit 31: same rank as another row */
};

struct LeaderboardRecord {
    /* 000 */ u32 checksum;  /* MATH_CalcChecksum8 over the rest, only 8 bits */
    /* 004 */ u16 name[12];
    /* 01c */ u32 character;
};

struct Leaderboards {
    /* 000 */ LeaderboardEntry nearRows[LEADERBOARD_PAGE_ROWS];
    /* 180 */ LeaderboardEntry friendRows[LEADERBOARD_FRIEND_ROWS];
    /* 1180 */ LeaderboardEntry topRows[LEADERBOARD_PAGE_ROWS];
    /* 1300 */ s32 type;  /* LeaderboardType */
    /* 1304 */ u32 loadedMask;  /* 1 << type */
    /* 1308 */ u8 track;
    /* 1309 */ u8 isFinished;
    /* 130a */ u8 pad_130a[0x2];
    /* 130c */ u32 unk_130c;
    /* 1310 */ u32 unk_1310;
    /* 1314 */ u32 regionMask;  /* ff, 4 for an upload */
    /* 1318 */ u32 ownOrder;
    /* 131c */ u32 total;
    /* 1320 */ u32 unk_1320;
    /* 1324 */ u8 isRequestActive;
    /* 1325 */ u8 pad_1325[0x3];
    /* 1328 */ u32 emptyMask;  /* 1 << type: request failed or no rows */
    /* 132c */ u32 rowCount;
    /* 1330 */ s32 state;  /* LeaderboardState */
    /* 1334 */ u8 counts[LEADERBOARD_TYPE_COUNT];
    /* 1337 */ u8 pad_1337[0x1];
    /* 1338 */ u32 dwcModes[LEADERBOARD_TYPE_COUNT];  /* {NEAR, FRIENDS, TOPLIST} */
    /* 1344 */ s32 page;  /* friends only, 6 rows each */
    /* 1348 */ StringKey errorKey;  /* StringKey("LEADERBOARD_ERROR_...") or ("LEADERBOARD_DWC_RNK_...") */
};

typedef void (*ScriptNative)(ScriptVm *vm, ScriptCall *call);

struct ScriptNativeLibrary {
    /* 000 */ const ScriptNative *functions;
    /* 004 */ const u32 *count;
};

struct UnkStruct_0204e3c0 {
    u8 pad0[0x1ac];
    LeaderboardEntry slots[64];
    u8 pad11ac[0x154];
    s32 f1300;
    u8 pad1304[0x24];
    u32 flags;
    u8 pad132c[9];
    u8 mode;
};

struct UnkStruct_0204e510 {
    u8 pad0[0x1300];
    s32 f1300;
    u32 f1304;
    u8 f1308;
    u8 pad1309[0xb];
    s32 f1314;
    u8 f1318[0xc];
    u8 f1324;
    u8 pad1325[7];
    s32 f132c;
    s32 f1330;
    u8 pad1334[4];
    s32 arr[1];
};

struct UnkObj_0204ec54 {
    u8 pad[0x1300];
    u32 f1300;
    u8 pad1304[0x14];
    u32 f1318;
    u8 f131c[0xc];
    u32 f1328;
    u32 f132c;
    u32 f1330;
    u8 pad1334[0x14];
    u32 f1348;
};

struct UnkStruct_0204f168 {
    u8 pad[0x1300];
    s32 mode;
    u8 pad1304[4];
    u8 f1308;
    u8 pad1309[0xb];
    u32 f1314;
    u8 pad1318[0x18];
    s32 f1330;
    u8 f1334[4];
    u32 f1338[3];
};

struct UnkStruct_0204dd98_e {
    u32 f0;
    u8 a[11];
    u8 b[11];
    u8 c[16];
    u8 pad2a[2];
    u32 f2c;
    u8 f30;
    u8 f31;
    u32 f34;
    u32 f38;
    u32 f3c;
};

struct UnkStruct_0204dd98 {
    UnkStruct_0204dd98_e e0[6];
    UnkStruct_0204dd98_e e1[64];
    UnkStruct_0204dd98_e e2[6];
    u32 f1300;
    u32 f1304;
    u8 f1308;
    u8 f1309;
    u32 f130c;
    u32 f1310;
    u32 f1314;
    u32 f1318;
    u32 f131c;
    u32 f1320;
    u8 f1324;
    u32 f1328;
    u32 f132c;
    u32 f1330;
    u8 f1334[3];
    u32 f1338;
    u32 f133c;
    u32 f1340;
    u32 f1344;
    u32 f1348;
};

struct UnkReq_02051418 {
    u8 pad0[0x14];
    u8 f14[1];
};

struct UnkArg_02050a4c {
    u8 pad0[8];
    u8 *type;   /* 0x08 */
    u32 *val;   /* 0x0c */
};

struct UnkReq_02050c7c {
    u8 pad0[0xc];
    s32 *fc;
};

struct UnkReq_w14 {
    u8 pad0[8];
    u8 *f8;   /* argument types */
    s32 *fc;  /* argument values */
    s32 f10;
    u8 f14[1];
};

struct UnkReq_0205110c {
    u8 pad0[0x14];
    u8 f14[1];
};

struct UnkPlayer_w14 {
    u8 pad0[5];
    u8 f5; /* bit7: set, bits0-6: value */
    u8 f6;
    u8 f7;
    u8 f8;
    u8 f9_b01 : 2;
    u8 f9_b2 : 1;
    u8 f9_hi : 5;
    u8 fa_b0 : 1;
    u8 fa_b1 : 1;
    u8 fa_b2 : 1;
    u8 fa_b3 : 1;
    u8 fa_b45 : 2;
    u8 fa_hi : 2;
};

struct UnkReq_0204fc90 {
    u8 pad0[0xc];
    s32 *fc;
    s32 f10;
    u8 f14[1];
};

struct UnkReq_02050e20 {
    u8 pad0[0xc];
    s32 *fc;
    s32 f10;
    u8 f14[1];
};

struct UnkReq_02050d48 {
    u8 pad0[0xc];
    s32 *fc;
    s32 f10;
    u8 f14[1];
};

struct UnkReq_02050d90 {
    u8 pad0[0xc];
    s32 *fc;
    s32 f10;
    u8 f14[1];
};

struct UnkReq_02050cb8 {
    u8 pad0[0xc];
    s32 *fc;
    s32 f10;
    u8 f14[1];
};

struct UnkReq_02050dd8 {
    u8 pad0[0xc];
    s32 *fc;
    s32 f10;
    u8 f14[1];
};

struct UnkPkt_02050b3c {
    s32 id;
    s32 val;
    u32 lo;
    u32 start;
    u32 hi;
};

struct UnkArg_02050b3c {
    u8 pad0[8];
    u8 *type;
    UnkPkt_02050b3c *pkt;
    s32 mode;
    u8 f14[4];
};

struct UnkArg_0204fea8 {
    u8 pad0[8];
    u8 *type;   /* 0x08 */
    u32 *val;   /* 0x0c */
};

struct UnkReq_020513d8 {
    u8 pad0[0x14];
    u8 f14[1];
};

struct UnkReq_020519a8 {
    u8 pad0[0x14];
    u8 f14[1];
};

struct UnkObj_0204f714 {
    u8 pad[0x14];
    u8 f14[4];
};

struct UnkReq_02051a08 {
    u8 pad0[0xc];
    s32 *fc;
    s32 f10;
    u8 f14[1];
};

struct UnkOut_02050260 {
    u8 pad0[8];
    char *f8;
};

struct UnkArgs_02050260 {
    UnkOut_02050260 *f0;
    u32 f4;
};

struct UnkReq_02050260 {
    u8 pad0[0xc];
    UnkArgs_02050260 *fc;
};

struct UnkPkt_020516d0 {
    s32 f0;
    s32 f4;
};

struct UnkArg_020516d0 {
    u8 pad0[8];
    u8 *type;
    UnkPkt_020516d0 *pkt;
};

struct UnkReq_02051664 {
    u8 pad0[0x14];
    u8 f14[1];
};

struct UnkObj_0204f808 {
    u8 pad[0x14];
    u8 f14[4];
};

struct UnkArgs_0205040c {
    void *f0;
    u32 f4;
};

struct UnkReq_0205040c {
    u8 pad0[0xc];
    UnkArgs_0205040c *fc;
    s32 f10;
    u8 f14[1];
};

struct UnkReq_02051358 {
    u8 pad0[0x14];
    u8 f14[8];
};

struct UnkMsg_0204f888 {
    u8 pad[8];
    s32 f8;
    u32 fc;
    u32 f10;
};

struct UnkPkt_0204f634 {
    s32 type;
    u32 val;
};

struct UnkArg_0204f634 {
    u8 pad0[0xc];
    UnkPkt_0204f634 *pkt;
    s32 len;
};

struct UnkReq_02050f90 {
    u8 pad0[0xc];
    s32 *fc;
    s32 f10;
    u8 f14[1];
};

struct UnkArg_02051538 {
    u8 pad0[0x14];
    u8 f14[4];
};

struct UnkPkt_020517d8 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
};

struct UnkArg_020517d8 {
    u8 pad0[0xc];
    UnkPkt_020517d8 *pkt;
    s32 mode;
    u8 f14[4];
};

struct UnkReq_02051020 {
    u8 pad0[0xc];
    s32 *fc;
    s32 f10;
    u8 f14[1];
};

struct UnkArgs_02050360 {
    void *f0;
    u32 f4;
};

struct UnkReq_02050360 {
    u8 pad0[0xc];
    UnkArgs_02050360 *fc;
    s32 f10;
    u8 f14[1];
};

struct UnkArg_02050818 {
    u8 pad0[8];
    u8 *type;   /* 0x08 */
    u32 *val;   /* 0x0c */
    s32 count;  /* 0x10 */
};

struct UnkArg_020508bc {
    u8 pad0[8];
    u8 *type;   /* 0x08 */
    u32 *val;   /* 0x0c */
    s32 count;  /* 0x10 */
};

struct U16x3 { u16 v[3]; };

struct U32x3 { u32 v[3]; };

#ifdef __cplusplus
extern "C" {
#endif

extern const U16x3 kUtf8Codes;
extern const U16x3 kUtf8Chars;
extern const U32x3 kUtf8ExtraBytes;
extern u16 kUnprintableChars[];
extern char data_02108470[];
extern const char data_02108474[];
extern char data_02108484[];
extern char data_0210849c[];
extern char data_021084c0[];
extern char data_021084e4[];
extern char data_02108504[];
extern char data_0210852c[];
extern char data_02108558[];
extern char data_02108584[];
extern char data_021085ac[];
extern char data_021085d4[];
extern char data_02108600[];
extern char data_02108628[];
extern char data_02108650[];
extern char data_02108678[];
extern const char data_021086a4[];
extern const char data_021086a8[];
extern char data_021086ac[];
extern char data_021086d0[];
extern char data_021086e8[];
extern char data_02108700[];
extern char data_02108718[];
extern char data_02108734[];
extern char data_02108754[];
extern char data_02108774[];
extern char data_02108794[];
extern char data_021087b0[];
extern char data_021087d0[];
extern char data_021087f0[];
extern char data_021087f4[];
extern char data_021087f8[];
extern char data_0210880c[];
extern char data_0210883c[];
extern FrontEnd *gFrontEnd;
extern u8 gLeaderboardTimes[];
extern s8 sPrintableText[];
extern s8 sNarrowText[];
extern u8 data_027e018c[];

s32 LeaderboardTimes_SetBestLap(s32 p0, s32 p1, s32 p2);
s32 LeaderboardTimes_GetBestLap(s32 p0, s32 p1);
s32 LeaderboardTimes_SetCharacter(s32 p0, s32 p1, s32 p2);
void LeaderboardTimes_SetUploadPending(s32 p0, s32 p1, s32 p2);
BOOL LeaderboardEntry_SetRankText(LeaderboardEntry *o, s32 v);
s32 LeaderboardEntry_CompareLastUpdate(u8 *p0, u8 *p1);
UnkStruct_0204dd98 *Leaderboards_ctor(UnkStruct_0204dd98 *o);
u8 Leaderboards_Update(Leaderboards *o, u32 x);
u8 Leaderboards_GetEntryCharacter(Leaderboards *o, u32 idx);
char *Leaderboards_GetEntryRankText(Leaderboards *o, u32 idx);
char *Leaderboards_GetEntryName(Leaderboards *o, u32 idx);
char *Leaderboards_GetEntryTimeText(Leaderboards *o, u32 idx);
u32 Leaderboards_GetEntryLastUpdate(Leaderboards *o, u32 idx);
s32 Leaderboards_GetNextType(UnkStruct_0204e3c0 *o);
u8 Leaderboards_CountNeededRequests(Leaderboards *o, u32 x);
void Leaderboards_Process(UnkStruct_0204e510 *o);
void Leaderboards_RequestOrder(Leaderboards *o, u32 a, u32 b);
void Leaderboards_RequestScores(Leaderboards *o, u32 a, u32 b, u32 c, u32 time);
BOOL Leaderboards_UploadPendingTimes(Leaderboards *o);
void Leaderboards_PutScore(Leaderboards *o, u32 idx, u32 b);
u32 Leaderboards_ReadResults(UnkObj_0204ec54 *o);
void Leaderboards_SetEntry(u8 *o, s32 idx, DWCRnkData *p, u32 val);
BOOL Leaderboards_RequestTable(UnkStruct_0204f168 *o, s32 idx, s32 force);
s32 Leaderboards_GetOwnRow(Leaderboards *o);
s8 Text_ToPrintableChar(u32 c, BOOL flag);
s8 *Text_ToPrintableAscii(const u16 *s, u32 fontKey);
s8 *Text_NarrowUtf16(const u16 *s);
u32 Text_ExpandUtf8(const u8 *src, u16 *dst, u32 n);
void ScriptNet_StartWirelessGuest(s32 p0, s32 p1);
void ScriptNet_StartWirelessHost(void *unused, u8 *o);
void ScriptNet_StartWfc(void *unused, u8 *o);
void ScriptNet_RunWfcUtility(void);
void ScriptNet_Stop(void);
void ScriptNet_ResetSession(void);
void ScriptNet_LeaveHost(void);
void ScriptNet_RequestMatch(void *o, UnkArg_0204f634 *arg);
void ScriptNet_GetMatchMode(void *p0, UnkObj_0204f714 *p1);
void ScriptNet_GetMatchState(void *unused, u8 *o);
void ScriptNet_GetConnectedHostCount(s32 p0, s32 p1);
void ScriptNet_GetErrorCode(s32 p0, s32 p1);
void ScriptNet_GetErrorType(s32 p0, s32 p1);
void ScriptNet_IsMatchError(s32 p0, s32 p1);
void ScriptNet_HasWfcFailed(void *p0, UnkObj_0204f808 *p1);
void ScriptNet_GetErrorTextKey(s32 p0, s32 p1);
void ScriptNet_LeaveMatch(void);
void ScriptNet_Update(void);
void ScriptNet_OnEvent(void *unused, UnkMsg_0204f888 *msg);
void ScriptNet_DispatchEvents(void);
void ScriptNet_GetEvents(u8 *a, UnkReq_0204fc90 *o);
void ScriptNet_KeepEvents(void);
void ScriptNet_SetSyncState(s32 p0, u8 *p1);
void ScriptNet_GetSyncState(s32 p0, s32 p1);
void ScriptNet_GetPlayerSyncState(s32 p0, u8 *p1);
void ScriptNet_IsSynced(s32 p0, s32 p1);
void ScriptNet_HaveOthersReachedSyncState(s32 p0, s32 p1);
void ScriptNet_GetPlayerCount(void *unused, u8 *o);
void ScriptNet_GetLinkType(s32 p0, s32 p1);
void ScriptNet_GetLinkState(s32 p0, s32 p1);
void ScriptNet_GetLinkLevel(s32 p0, s32 p1);
void ScriptNet_IsEntryClosed(void *unused, u8 *o);
void ScriptNet_IsJoined(s32 p0, s32 p1);
void ScriptNet_GetHostCount(s32 p0, s32 p1);
void ScriptNet_GetHostInfo(void *unused, UnkArg_0204fea8 *req);
void ScriptNet_CloseEntry(void);
void ScriptNet_OpenEntry(void);
void ScriptNet_JoinHost(s32 p0, u8 *p1);
void ScriptNet_IsPlayerActive(s32 p0, u8 *p1);
void ScriptNet_GetLocalPlayer(s32 p0, s32 p1);
void ScriptNet_InitDwc(s32 p0, s32 p1);
void ScriptNet_ClearDwcInitResult(void);
void ScriptNet_HasWfcProfile(s32 p0, s32 p1);
void ScriptNet_IsValidConsole(s32 p0, s32 p1);
void ScriptNet_GetPlayerName(void *unused, UnkReq_02050260 *o);
void ScriptNet_ResetPlayers(void);
void ScriptNet_unk_020502d0(void);
void ScriptNet_SetOwnedTracks(void);
void ScriptNet_unk_02050360(void *unused, UnkReq_02050360 *o);
void ScriptNet_IsTrackOwned(void *unused, UnkReq_0205040c *o);
void ScriptNet_PickRandomSeed(void);
void ScriptNet_GetRandomSeed(void *unused, UnkReq_w14 *o);
void ScriptNet_SetMode(void *unused, UnkReq_w14 *o);
void ScriptNet_GetMode(void *unused, UnkReq_w14 *o);
void ScriptNet_SetCharacter(s32 p0, u8 *p1);
void ScriptNet_GetCharacter(void *unused, UnkReq_w14 *o);
void ScriptNet_SetTrackVote(s32 p0, u8 *p1);
void ScriptNet_GetTrackVote(void *unused, UnkReq_w14 *o);
void ScriptNet_SetVoted(s32 p0, u8 *p1);
void ScriptNet_HasVoted(void *unused, UnkReq_w14 *o);
void ScriptNet_SetCharacterLocked(void *unused, UnkReq_w14 *o);
void ScriptNet_IsCharacterLocked(void *unused, UnkReq_w14 *o);
void ScriptNet_unk_02050818(s32 p0, UnkArg_02050818 *p1);
void ScriptNet_unk_020508bc(s32 p0, UnkArg_020508bc *p1);
void ScriptNet_SetLeader(void *self, UnkReq_w14 *r);
void ScriptNet_GetLeader(void *unused, UnkReq_w14 *o);
void ScriptNet_ClearArray(s32 p0, UnkArg_02050a4c *p1);
void ScriptNet_CountFriendsInSession(void *unused, UnkReq_w14 *o);
void ScriptNet_GetFriendsByStatus(void *unused, UnkArg_02050b3c *arg);
void ScriptNet_CopyFriendName(void *unused, UnkReq_02050c7c *o);
void ScriptNet_GetFriendName(void *unused, UnkReq_02050cb8 *o);
void ScriptNet_GetFriendStatus(s32 p0, u8 *p1);
void ScriptNet_GetFriendGameStatus(void *unused, UnkReq_02050d48 *o);
void ScriptNet_GetFriendMaxPlayers(void *unused, UnkReq_02050d90 *o);
void ScriptNet_GetFriendPlayerCount(void *unused, UnkReq_02050dd8 *o);
void ScriptNet_GetFriendDataType(void *unused, UnkReq_02050e20 *o);
void ScriptNet_IsFriendConfirmed(s32 p0, u8 *p1);
void ScriptNet_IsPlayerReady(void *unused, UnkReq_w14 *o);
void ScriptNet_SetLocalPlayerReady(void *unused, UnkReq_w14 *o);
void ScriptNet_SendHello(void);
void ScriptNet_UpdateLeaderboards(u8 *a, UnkReq_02050f90 *o);
void ScriptNet_UploadTimeTrialScores(void *unused, UnkReq_02051020 *o);
void ScriptNet_GetLeaderboardError(s32 p0, s32 p1);
void ScriptNet_CreateLeaderboards(s32 p0, s32 p1);
void ScriptNet_DestroyLeaderboards(void *unused, UnkReq_0205110c *o);
void ScriptNet_GetPendingUploadCount(void *unused, u8 *o);
void ScriptNet_GetLeaderboardTrack(s32 p0, s32 p1);
void ScriptNet_GetLeaderboardEntryRank(s32 p0, u8 *p1);
void ScriptNet_GetLeaderboardEntryName(s32 p0, u8 *p1);
void ScriptNet_GetLeaderboardEntryCharacter(s32 p0, u8 *p1);
void ScriptNet_GetLeaderboardEntryTime(s32 p0, u8 *p1);
void ScriptNet_GetLeaderboardEntryLastUpdate(s32 p0, u8 *p1);
void ScriptNet_NextLeaderboardType(void *unused, UnkReq_02051358 *o);
void ScriptNet_GetLeaderboardType(s32 p0, s32 p1);
void ScriptNet_GetNextLeaderboardType(s32 p0, s32 p1);
void ScriptNet_GetLeaderboardEntryCount(void *unused, UnkReq_020513d8 *o);
void ScriptNet_AreAllLeaderboardsEmpty(void *unused, UnkReq_02051418 *o);
void ScriptNet_StartSingleCardHost(void);
void ScriptNet_StopSingleCardHost(void);
void ScriptNet_UpdateSingleCardHost(void *unused, UnkArg_02051538 *arg);
void ScriptNet_HasSingleCardGuest(void *unused, UnkReq_02051664 *o);
void ScriptNet_StoreSingleCardGuestName(void);
void ScriptNet_GetSingleCardPlayerName(void *unused, UnkArg_020516d0 *arg);
void ScriptNet_KickSingleCardGuest(void);
void ScriptNet_StartSingleCardRace(s32 p0, u8 *p1);
void ScriptNet_UpdateSingleCardStart(void *unused, UnkArg_020517d8 *arg);
void ScriptNet_CancelSingleCardStart(void);
void ScriptNet_UpdateFriendServer(void);
void ScriptNet_NextLeaderboardPage(void);
void ScriptNet_PrevLeaderboardPage(void);
void ScriptNet_GetLeaderboardPageCount(void *unused, UnkReq_020519a8 *o);
void ScriptNet_GetLeaderboardOwnRow(s32 p0, s32 p1);
void ScriptNet_unk_02051a04(void);
void ScriptNet_GetPendingUploadTrack(void *unused, UnkReq_02051a08 *o);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MENU_SCRIPTNETWORK_H */
