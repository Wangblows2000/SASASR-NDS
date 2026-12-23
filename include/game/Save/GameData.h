#ifndef GAME_SAVE_GAMEDATA_H
#define GAME_SAVE_GAMEDATA_H

#include <nitro/types.h>
#include "base.h"
#include "libs/DWC/base/dwc_account.h"
#include "libs/DWC/friend/dwc_friend.h"

typedef struct DWCFriendData DWCFriendData;
typedef struct DWCUserData DWCUserData;
typedef struct Ent_02015484 Ent_02015484;
typedef struct Flags_02014e64 Flags_02014e64;
typedef struct FriendRecord FriendRecord;
typedef struct FriendRoster FriendRoster;
typedef struct FriendRosterAdapter FriendRosterAdapter;
typedef struct GameData GameData;
typedef struct GhostRecord GhostRecord;
typedef struct LeaderboardTimes LeaderboardTimes;
typedef struct License License;
typedef struct Options Options;
typedef struct RaceSetup RaceSetup;
typedef struct SaveBlock SaveBlock;
typedef struct SaveData SaveData;
typedef struct Save_02015484 Save_02015484;
typedef struct StaffLapTime StaffLapTime;
typedef struct TrackRecord TrackRecord;
typedef struct TrackTimes TrackTimes;
typedef struct UnkDefCnt_020ec315 UnkDefCnt_020ec315;
typedef struct UnkDefVal_020ec316 UnkDefVal_020ec316;
typedef struct UnkInner_02016684 UnkInner_02016684;
typedef struct UnkObj_02016684 UnkObj_02016684;
typedef struct UnkStruct_020159d0 UnkStruct_020159d0;
typedef struct UnkStruct_02015f1c UnkStruct_02015f1c;
typedef struct UnkStruct_0201657c UnkStruct_0201657c;
typedef struct UnkStruct_Save UnkStruct_Save;

#define LICENSE_COUNT        3
#define LICENSE_NAME_LENGTH  10
#define CUP_COUNT            6      /* Chao, Graffiti, Egg, Horror, Samba, Monkey */
#define MISSION_COUNT        55     /* 0x37 */
#define CHALLENGE_COUNT      50     /* 0x32 */
#define CHARACTER_COUNT      20     /* 0x14 */
#define TRACK_COUNT          24     /* 0x18: 8 environments * 3 difficulties */
#define MUSIC_COUNT          24
#define FRIEND_COUNT         64
#define MILES_MAX            99999999   /* 0x5f5e0ff */
#define CUP_RANK_NONE        3      /* start value: 0 = won, 1 = 2nd, 2 = 3rd, 3 = no podium place yet */
#define CUP_UNLOCKED        0x01
#define CUP_BONUS_AWARDED   0x02            /* one-time Grand Prix bonus already paid */
#define CUP_RANK_SHIFT      3               /* set with mask 0xfc, so bit 2 is cleared with it */
#define CUP_RANK_MASK       0xfc

typedef enum RaceType {
    RACE_TYPE_RACE = 0,
    RACE_TYPE_TIME_TRIAL = 1,
    RACE_TYPE_MISSION_FIRST = 2,
    RACE_TYPE_MISSION_LAST = 11,
    RACE_TYPE_MULTI_CARD_RACE = 12,
    RACE_TYPE_MULTI_CARD_ELIMINATOR = 13,
    RACE_TYPE_MULTI_CARD_BATTLE = 14,
    RACE_TYPE_SINGLE_CARD_RACE = 15,
    RACE_TYPE_TUTORIAL = 16
} RaceType;

typedef enum ChallengeId {
    CHALLENGE_MILES_250K = 0,
    CHALLENGE_MILES_500K = 1,
    CHALLENGE_MILES_1M = 2,
    CHALLENGE_MILES_2M = 3,
    CHALLENGE_MILES_3M = 4,
    CHALLENGE_MILES_4M = 5,
    CHALLENGE_FIRST_CUP_WIN = 6,
    CHALLENGE_WIN_ALL_RACES_OF_CUP = 7,
    CHALLENGE_WIN_ALL_CUPS = 8,
    CHALLENGE_TEN_CUPS = 9,
    CHALLENGE_PERSONAL_BEST_ANY = 10,
    CHALLENGE_PERSONAL_BEST_ALL = 11,
    CHALLENGE_STAFF_TIME_ANY = 12,
    CHALLENGE_STAFF_TIME_ALL = 13,
    CHALLENGE_MISSION_TEN_STARS_ANY = 14,
    CHALLENGE_PASS_STANDARD_MISSIONS = 15,
    CHALLENGE_PASS_STARRING_MISSIONS = 16,
    CHALLENGE_MISSION_TEN_STARS_ALL = 17,
    CHALLENGE_WFC_FRIEND = 18,
    CHALLENGE_WFC_WIN = 19,
    CHALLENGE_WFC_LAP_PLAYER = 20,
    CHALLENGE_WFC_40_HITS = 21,
    CHALLENGE_SHOP_ANY = 22,
    CHALLENGE_SHOP_ALL = 23,
    CHALLENGE_PLAY_ALL_RACERS = 24,
    CHALLENGE_PLAY_ALL_TRACKS = 25,
    CHALLENGE_LONG_DRIFT = 26,
    CHALLENGE_LONG_WHEELIE = 27,
    CHALLENGE_THREE_TRICKS = 28,
    CHALLENGE_FAST_START = 29,
    CHALLENGE_BOOST_OVER_LINE = 30,
    CHALLENGE_TEST_DRIVE = 31,
    CHALLENGE_ALL_STAR_THREE_HITS = 32,
    CHALLENGE_TRIPLE_ITEM_THREE_HITS = 33,
    CHALLENGE_ALTERNATE_FIRE_HIT = 34,
    CHALLENGE_RAM_OFF_COURSE = 35,
    CHALLENGE_WIN_IN_REVERSE = 36,
    CHALLENGE_WIN_WITH_ALL_STAR = 37,
    CHALLENGE_WIN_AFTER_LAST = 38,
    CHALLENGE_WIN_LEAD_TWO_LAPS = 39,
    CHALLENGE_NO_COLLISIONS = 40,
    CHALLENGE_100_EVENTS = 41,
    CHALLENGE_SONIC_OCEAN_RUIN = 42,
    CHALLENGE_TAILS_PINBALL_HIGHWAY = 43,
    CHALLENGE_EGGMAN_DARK_ARSENAL = 44,
    CHALLENGE_AIAI_SANDY_DRIFTS = 45,
    CHALLENGE_BILLY_ICICLE_VALLEY = 46,
    CHALLENGE_ALL_OTHERS = 47,
    CHALLENGE_ZOBIO_SEWER_SCRAPES = 48,
    CHALLENGE_BEAT_ROKKAKU_HILL = 49
} ChallengeId;

typedef enum CheatId {
    CHEAT_UNLOCK_EVERYTHING = 0,
    CHEAT_UNLOCK_MUSIC = 1,
    CHEAT_UNLOCK_TRACKS = 2,
    CHEAT_UNLOCK_RACERS = 3,
    CHEAT_UNLOCK_MISSIONS = 4,
    CHEAT_UNLOCK_CUPS = 5,
    CHEAT_SEGA_MILES = 6,
    CHEAT_UNLOCK_CHALLENGES = 7,
    CHEAT_ALL_STAR_PICKUP = 8
} CheatId;

typedef enum SaveResult {
    SAVE_RESULT_OK = 0,
    SAVE_RESULT_NO_CARD = -1,
    SAVE_RESULT_WRITE_ERROR = -2,
    SAVE_RESULT_BAD_CRC = -3,
    SAVE_RESULT_NO_SIGNATURE = -4
} SaveResult;

typedef enum AddFriendResult {
    ADD_FRIEND_ALREADY_LISTED = 0,
    ADD_FRIEND_OWN_KEY = 1,
    ADD_FRIEND_ROSTER_FULL = 2,
    ADD_FRIEND_NOT_READY = 3,
    ADD_FRIEND_ADDED = 5
} AddFriendResult;

struct FriendRecord {
    /* 000 */ u64 friendKey;  /* 12-digit friend code, 0 = not known yet */
    /* 008 */ char name [11];
    /* 013 */ u8 unk_13;  /* third argument of FriendRoster_AddFriend; both callers (code menu, network event 8) pass 1 */
};

struct FriendRoster {
    /* 000 */ DWCUserData userData;  /* size 40 */
    /* 040 */ DWCFriendData friends[FRIEND_COUNT];  /* 12 bytes each */
    /* 340 */ u16 unk_340;  /* cleared in GameData_ctor */
    /* 342 */ u8 unk_342[0x16];
    /* 358 */ u64 ownFriendKey;  /* the ctor clears it as two words */
    /* 360 */ FriendRecord records[FRIEND_COUNT];
};

struct FriendRosterAdapter {
    /* 000 */ void *vtable;
    /* 004 */ FriendRoster *roster;
};

struct License {
    /* 000 */ char name [11];  /* "License_Name", 10 characters + 0 */
    /* 00b */ u8 badge;  /* "License_Badge", portrait id */
    /* 00c */ u8 rank;  /* "License_Rank", 0 green, 1 blue, 2 amber, 3 red, 4 bronze, 5 silver, 6 gold */
    /* 00d */ u8 pad_d[3];
    /* 010 */ u32 segaMiles;  /* "License_SegaMiles", money to spend */
    /* 014 */ u32 racePoints;  /* "License_RacePoints", lifetime miles */
};

struct TrackRecord {
    /* 000 */ u16 frames;  /* 60 per second */
    /* 002 */ u8 license;  /* licence index + 1, 0 = no record (staff time counts) */
    /* 003 */ u8 character;
};

struct TrackTimes {
    /* 000 */ TrackRecord bestLap[TRACK_COUNT];
    /* 060 */ TrackRecord bestTotal[TRACK_COUNT];
};

struct Options {
    /* 000 */ u8 unk_0[2];
    /* 002 */ u16 unk_2;  /* [2] */
    /* 004 */ u8 rumble;  /* [1] "License_Rumble" */
    /* 005 */ u8 controlMethod;  /* [0] "License_ControlMethod", config A/B/C */
    /* 006 */ u8 musicVol;  /* [10] "License_MusicVol", 0..10 */
    /* 007 */ u8 fxVol;  /* [10] "License_FxVol", 0..10 */
    /* 008 */ u8 racerCount;  /* [6] race rules menu order: racers, laps, difficulty, items, hazards */
    /* 009 */ u8 lapCount;  /* [3] */
    /* 00a */ u8 aiDifficulty;  /* [0] 0 easy, 1 medium, 2 hard */
    /* 00b */ u8 pickupsEnabled;  /* [1] */
    /* 00c */ u8 trapsEnabled;  /* [1] */
    /* 00d */ u8 pad_d;
};

struct LeaderboardTimes {
    /* 000 */ u16 frames[TRACK_COUNT];
    /* 030 */ u8 character[TRACK_COUNT];
    /* 048 */ u8 uploadPending[3];  /* 24 bits, cleared after a successful upload */
};

struct SaveData {
    /* 000 */ u8 cups[CUP_COUNT];  /* CUP_ */
    /* 006 */ u8 missions[MISSION_COUNT];  /* MISSION_ */
    /* 03d */ u8 challenges[7];  /* 50 bits, ChallengeId, bit i & 7 of byte i >> 3 */
    /* 044 */ u8 ownedRacers[3];  /* 20 bits, first 8 free, "License_RacerOwned" */
    /* 047 */ u8 ownedTracks[3];  /* 24 bits, every third free, "License_StageOwned" */
    /* 04a */ u8 ownedMusic[3];  /* 24 bits, every third free, "License_MusicOwned" */
    /* 04d */ u8 playedRacers[3];  /* 20 bits */
    /* 050 */ u8 playedTracks[3];  /* 24 bits */
    /* 053 */ u8 timeTrialsCompleted[3];  /* 24 bits */
    /* 056 */ u8 staffTimesBeaten[3];  /* 24 bits */
    /* 059 */ u8 pad_59[3];
    /* 05c */ u32 timePlayed;  /* "License_TimePlayed" */
    /* 060 */ u16 racesByRacer[CHARACTER_COUNT];  /* largest = "License_FavouriteRacer" */
    /* 088 */ u16 racesByTrack[TRACK_COUNT];  /* largest = "License_FavouriteCourse" */
    /* 0b8 */ u16 totalSoloEvents;
    /* 0ba */ u16 totalSoloWins;
    /* 0bc */ u16 totalGroupEvents;
    /* 0be */ u16 totalGroupWins;
    /* 0c0 */ u8 cupPoints[CUP_COUNT];  /* best points per cup, 40 = all races won */
    /* 0c6 */ u16 totalRacesPlayed;
    /* 0c8 */ u16 totalTimeTrialsPlayed;
    /* 0ca */ u16 totalMissionsPlayed;
    /* 0cc */ u16 totalOtherEvents;  /* multi-card eliminator and battle (wireless or WFC) */
    /* 0ce */ u8 pad_ce[2];
    /* 0d0 */ u32 distanceTravelled;  /* shown / 10 */
    /* 0d4 */ u16 longestDrift;  /* frames */
    /* 0d6 */ u16 longestWheelie;  /* frames */
    /* 0d8 */ u16 longestJump;  /* frames */
    /* 0da */ u8 pad_da[2];
    /* 0dc */ u32 tricksPerformed;
    /* 0e0 */ u32 itemsCollected;
    /* 0e4 */ u32 itemHits;  /* opponents hit by items */
    /* 0e8 */ u32 allStarItemsUsed;
    /* 0ec */ u32 gimmicksDestroyed;
    /* 0f0 */ u8 wfcItemHits;  /* 40 = CHALLENGE_WFC_40_HITS */
    /* 0f1 */ u8 mostTricksInJump;  /* set with SetMaxU8 */
    /* 0f2 */ u8 cupsCompleted;  /* 10 = CHALLENGE_TEN_CUPS */
    /* 0f3 */ u8 giantEggsDestroyed;  /* CHALLENGE_BILLY_ICICLE_VALLEY */
    /* 0f4 */ u8 creaturesDestroyed;  /* CHALLENGE_ZOBIO_SEWER_SCRAPES */
    /* 0f5 */ u8 pad_f5[3];
};

struct RaceSetup {
    /* 000 */ s32 grandPrixTracks[4];
    /* 010 */ s32 grandPrixRaceCount;  /* set to 4 by the script */
    /* 014 */ s32 grandPrixRace;  /* 0..3 */
    /* 018 */ u8 grandPrixCup;  /* "RaceSettings_CurrentGPCupIndex" */
    /* 019 */ u8 unk_ae5[0x23];
    /* 03c */ s32 raceType;  /* [0] RaceType */
    /* 040 */ s32 racerCount;  /* [6] "RaceSettings_NumRacers" */
    /* 044 */ s32 lapCount;  /* [0] "RaceSettings_NumLaps" */
    /* 048 */ s32 aiDifficulty;  /* [0] "RaceSettings_AIDifficulty" */
    /* 04c */ s32 pickupsEnabled;  /* [1] "RaceSettings_Items"; mission key "Pickups" On/Off */
    /* 050 */ s32 trapsEnabled;  /* [1] "RaceSettings_GimmicksAllowed" */
    /* 054 */ s32 timeLimit;  /* [0] frames; mission key "TimeLimit" * 60 */
    /* 058 */ s32 controllerType[8];  /* [0, 1...] 0 local, 1 AI, 2 network */
    /* 078 */ s32 character[8];  /* [5, 1, 0, 3, 4, 5] */
    /* 098 */ s32 netPlayer[8];
    /* 0b8 */ const char *trackName;  /* [0] */
    /* 0bc */ s32 environment;  /* [1] "RaceSettings_Environment" */
    /* 0c0 */ s32 trackDifficulty;  /* [0] "RaceSettings_TrackDifficulty" */
    /* 0c4 */ s32 itemsLayer;  /* [-1] mission key "ItemsLayer" (912f5679): entity group to load */
    /* 0c8 */ s32 forcedPickup;  /* [0] the only pickup kind, when mission key "Pickups" names one */
    /* 0cc */ s32 missionIndex;  /* [0] "RaceSettings_MissionIndex" */
    /* 0d0 */ s32 starTargets[10];  /* [10, 20 .. 100] mission value needed for 1..10 stars */
    /* 0f8 */ s32 missionRank;  /* saved stars of the mission at its start (SaveData_GetMissionRank) */
    /* 0fc */ u8 unk_bc8;  /* [1] */
    /* 0fd */ u8 unk_bc9;  /* [1] */
    /* 0fe */ u8 missionTrapsEnabled;  /* [1] mission key "Traps" */
    /* 0ff */ u8 projectilesHitTraps;  /* [0] set by modes 10, 11, 14 (seg08) */
    /* 100 */ u8 unk_bcc;
    /* 101 */ u8 disableAllStar;  /* "RaceSettings_DisableAllStar" */
    /* 102 */ u8 unk_bce;
    /* 103 */ u8 unk_bcf;  /* [1] script key c196bd30 */
    /* 104 */ u8 unk_bd0;  /* [0] script key 2ab90129 */
    /* 105 */ u8 hasQuit;  /* "Result_RacerQuit", set by the pause menu */
    /* 106 */ u8 unk_bd2;
    /* 107 */ u8 unk_bd3;  /* [0] */
    /* 108 */ u8 hasInfiniteBullets;  /* [0] mission key "Pickups" = "InfiniteBullets" (2ccac0ed) */
    /* 109 */ u8 isWrongWayResetEnabled;  /* [1] (seg08) */
    /* 10a */ u8 isStarringMission;  /* [0] */
    /* 10b */ u8 unk_bd7;
    /* 10c */ s32 trackIndex;  /* 0..23 */
    /* 110 */ u32 previousBestTotal;  /* read before the time trial result is stored */
    /* 114 */ u32 previousBestLap;
    /* 118 */ s32 endMarkerNode;  /* [0] path node of the MissionEndMarker (seg08) */
    /* 11c */ u8 hadBeatenStaffTime;  /* [0]: staff time was already beaten before this run */
    /* 11d */ u8 pad_be9[3];
    /* 120 */ u32 lapTimes[5];  /* frames of the local racer */
    /* 134 */ u32 unk_c00;  /* read by a script native only; seg16 suggests completed laps, no writer found */
    /* 138 */ u8 timeTrialRecordCount;  /* new records of this run, 2000 miles each (seg16) */
    /* 139 */ u8 pad_c05[3];
};

struct GhostRecord {
    /* 000 */ u16 size;  /* bytes used, max 800 */
    /* 002 */ u8 data[0x800];  /* input recording from Racer_GetGhostData / Racer_GetGhostDataSize (block ends at 802) */
};

struct GameData {
    /* 000 */ s32 lastSaveResult;  /* SaveResult */
    /* 004 */ SaveBlock *mainBlock;  /* licenses + trackTimes, 108 bytes */
    /* 008 */ SaveBlock *licenseDataBlock;  /* options .. friendRoster, 9b4 bytes */
    /* 00c */ SaveBlock *ghostBlock;  /* ghost, 802 bytes */
    /* 010 */ License licenses[LICENSE_COUNT];
    /* 058 */ TrackTimes trackTimes;
    /* 118 */ Options options;
    /* 126 */ LeaderboardTimes leaderboardTimes;
    /* 172 */ u8 pad_172[0x2];
    /* 174 */ SaveData saveData;  /* 0171: 3 bytes padding */
    /* 26c */ FriendRoster friendRoster;
    /* acc */ RaceSetup raceSetup;  /* not saved */
    /* c08 */ GhostRecord ghost;
    /* 140a */ u8 pad_140a[0x6];
    /* 1410 */ u8 isSavingDisabled;  /* 1 on a download-play child */
    /* 1411 */ u8 isLicenseSavePending;  /* tentative; FE_Memcard saves the main block when set, nothing sets it to 1 */
    /* 1412 */ u8 isWfcDataDirty;  /* roster or own WFC data changed */
    /* 1413 */ u8 pad_1413;
    /* 1414 */ u32 mainBlockId;  /* id from the card manager (index + 1, 0 = failed) */
    /* 1418 */ u32 licenseDataBlockIds[LICENSE_COUNT];
    /* 1424 */ u32 ghostBlockIds[TRACK_COUNT];
    /* 1484 */ u8 currentLicense;
    /* 1485 */ u8 currentGhostTrack;
    /* 1486 */ u8 pad_1486[2];
    /* 1488 */ FriendRosterAdapter friendRosterAdapter;
};

struct StaffLapTime {
    /* 000 */ u8 track;  /* equal to the index */
    /* 001 */ u8 character;
    /* 002 */ u16 frames;  /* one lap; the total is 3 laps */
};

struct UnkInner_02016684 { u8 pad0[0x358]; s64 f358; };

struct UnkObj_02016684 { u32 f0; UnkInner_02016684 *f4; };

struct Ent_02015484 {
    u8 name[10];
    u8 fa;
    u8 padb[0x14 - 0xb];
};

struct Save_02015484 {
    u8 pad0[0x368];
    Ent_02015484 ents[8];
};

struct UnkStruct_02015f1c {
    u8 pad0[0xacc - 0x0];
    s32 facc[4]; /* 0xacc */
    s32 fadc; /* 0xadc */
    s32 fae0; /* 0xae0 */
    u8 padae4[0xb08 - 0xae4];
    s32 fb08; /* 0xb08 */
    s32 fb0c; /* 0xb0c */
    s32 fb10; /* 0xb10 */
    s32 fb14; /* 0xb14 */
    s32 fb18; /* 0xb18 */
    s32 fb1c; /* 0xb1c */
    s32 fb20; /* 0xb20 */
    s32 fb24[8]; /* 0xb24 */
    s32 fb44[8]; /* 0xb44 */
    u8 padb64[0xb84 - 0xb64];
    s32 fb84; /* 0xb84 */
    s32 fb88; /* 0xb88 */
    s32 fb8c; /* 0xb8c */
    s32 fb90; /* 0xb90 */
    s32 fb94; /* 0xb94 */
    s32 fb98[11]; /* 0xb98 */
    u8 padbc4[0xbc8 - 0xbc4];
    u8 fbc8; /* 0xbc8 */
    u8 fbc9; /* 0xbc9 */
    u8 fbca; /* 0xbca */
    u8 fbcb; /* 0xbcb */
    u8 padbcc[0xbcf - 0xbcc];
    u8 fbcf; /* 0xbcf */
    u8 fbd0; /* 0xbd0 */
    u8 padbd1[0xbd3 - 0xbd1];
    u8 fbd3; /* 0xbd3 */
    u8 fbd4; /* 0xbd4 */
    u8 fbd5; /* 0xbd5 */
    u8 fbd6; /* 0xbd6 */
    u8 padbd7[0xbe4 - 0xbd7];
    s32 fbe4; /* 0xbe4 */
    u8 fbe8; /* 0xbe8 */
};

struct UnkStruct_Save {
    s32 result;
    u32 pad4;
    void *obj;         /* 0x08 */
    u32 padc;
    u8 data10[0x48];
    u8 pad58[0x1410 - 0x58];
    u8 flag;           /* 0x1410 */
    u8 pad1411;
    u8 dirty;          /* 0x1412 */
    u8 pad1413;
    u32 arg;           /* 0x1414 */
    u32 slots[3];      /* 0x1418 */
    u32 slots2[0x18];  /* 0x1424 */
    u8 cur;            /* 0x1484 */
    u8 cur2;           /* 0x1485 */
};

struct Flags_02014e64 {
    u8 pad0[5];
    u8 f5;
};

struct UnkDefVal_020ec316 { u16 val; u8 pad[2]; };

struct UnkDefCnt_020ec315 { u8 cnt; u8 pad[3]; };

#ifdef __cplusplus
extern "C" {
#endif

extern StaffLapTime kStaffLapTimes[];
extern UnkDefCnt_020ec315 data_020ec315[];
extern UnkDefVal_020ec316 data_020ec316[];
extern u32 kLicenseRankMiles[7];
extern u8 SaveBlock_vtable[];
extern u8 FriendRosterAdapter_vtable[];
extern Flags_02014e64 sNewChallenges;

void SaveData_Reset(SaveData *o);
s32 SaveData_GetNextNewChallenge(void);
void SaveData_SetChallengeNew(u32 n, BOOL set);
u32 License_GetRankMiles(s32 i);
void SaveData_UnlockRankChallenges(void *o, u32 t);
s32 GameData_GetLicense(s32 p0, s32 p1);
s32 GameData_GetCurrentLicenseIndex(s32 p0, s32 p1);
BOOL SaveData_IsChallengeUnlocked(u8 *o, s32 i);
s32 SaveData_GetMissionRank(s32 p0, s32 p1);
s32 SaveData_GetCupRank(s32 p0, s32 p1);
BOOL SaveData_IsCupUnlocked(u8 *o, s32 i);
s32 SaveData_GetTotalStars(u8 *o);
s32 SaveData_GetOwnedTrackBits(s32 p0);
BOOL SaveData_IsRacerOwned(u8 *o, s32 i);
BOOL SaveData_IsTrackOwned(u8 *o, s32 i);
BOOL SaveData_IsMusicOwned(u8 *o, s32 i);
BOOL SaveData_IsMissionUnlocked(u8 *o, s32 i);
s32 SaveData_IsMissionPassed(s32 p0, s32 p1);
s32 SaveData_IsMissionPlayed(s32 p0, s32 p1);
BOOL SaveData_AreAllMissionsPassed(u8 *o);
void SaveData_UnlockChallenge(SaveData *o, s32 i);
void SaveData_SetMissionRank(SaveData *o, s32 idx, u32 val);
void SaveData_SetCupRank(SaveData *o, s32 idx, u32 val);
s32 SaveData_IsCupBonusAwarded(s32 p0, s32 p1);
void SaveData_SetCupBonusAwarded(u8 *o, s32 i, BOOL on);
void SaveData_SetRacerOwned(s32 p0, s32 p1);
void SaveData_SetTrackOwned(s32 p0, s32 p1);
void SaveData_SetMusicOwned(s32 p0, s32 p1);
void SaveData_CheckShopChallenges(SaveData *o);
s32 SaveData_GetPercentUnlocked(u8 *o);
void SaveData_SetMissionUnlocked(s32 p0, s32 p1);
void SaveData_SetCupUnlocked(s32 p0, s32 p1);
void SaveData_SetMissionPassed(SaveData *o, s32 idx);
BOOL SaveData_SetTimeTrialCompleted(SaveData *o, u32 idx);
BOOL SaveData_IsTimeTrialCompleted(u8 *o, s32 i);
void SaveData_SetStaffTimeBeaten(s32 p0, s32 p1);
BOOL SaveData_IsStaffTimeBeaten(u8 *o, s32 i);
s32 SaveData_AreAllStaffTimesBeaten(s32 p0);
s32 SaveData_CountChallenges(u8 *o);
void SaveData_CheckAllChallenges(SaveData *o);
void SaveData_SetRacerPlayed(s32 p0, s32 p1);
void SaveData_SetTrackPlayed(s32 p0, s32 p1);
void SaveData_SetMissionPlayed(s32 p0, s32 p1);
BOOL SaveData_IsRacerPlayed(u8 *o, s32 i);
BOOL SaveData_IsTrackPlayed(u8 *o, s32 i);
u8 SaveData_GetBit(void *o, s32 i, u8 *bits);
void SaveData_SetBit(s32 p0, s32 p1, s32 p2);
void SaveData_ClearBit(s32 p0, s32 p1, s32 p2);
void SaveData_IncrementU8(s32 p0, u8 *p1);
void SaveData_IncrementU16(s32 p0, u8 *p1);
void SaveData_IncrementU32(s32 p0, u8 *p1);
void SaveData_SetMaxU8(s32 p0, u8 *p1, s32 p2);
void SaveData_SetMaxU16(s32 p0, u8 *p1, s32 p2);
u16 TrackTimes_GetBestLap(TrackRecord *o, u32 id);
u8 TrackTimes_GetBestLapCharacter(TrackRecord *o, u32 id);
s32 TrackTimes_GetBestLapLicense(s32 p0, s32 p1);
void TrackTimes_SetBestLap(s32 p0, s32 p1, s32 p2);
void TrackTimes_SetBestLapCharacter(s32 p0, s32 p1, s32 p2);
void TrackTimes_SetBestLapLicense(s32 p0, s32 p1, s32 p2);
void TrackTimes_ClearBestLap(s32 p0, s32 p1);
int TrackTimes_GetBestTotal(TrackTimes *o, u32 id);
int TrackTimes_GetStaffTotal(int unused, u32 id);
void TrackTimes_SetBestTotal(s32 p0, s32 p1, s32 p2);
void TrackTimes_SetBestTotalCharacter(s32 p0, s32 p1, s32 p2);
void TrackTimes_SetBestTotalLicense(s32 p0, s32 p1, s32 p2);
void FriendRoster_FormatFriendKey(u64 value, char *buf);
BOOL FriendRoster_ResetUserData(FriendRoster *p);
void FriendRoster_UpdateFriendKey(FriendRoster *p);
bool FriendRoster_SetFriendName(Save_02015484 *o, s32 slot, const u16 *name, BOOL force);
s32 FriendRoster_AddFriend(FriendRoster *o, const DWCFriendData *key, s32 mode, s32 arg);
BOOL FriendRoster_IsFull(FriendRoster *p);
int FriendRoster_GetCount(FriendRoster *p);
s32 FriendRoster_DeleteFriend(s32 p0, s32 p1);
s32 FriendRoster_IsFriendConfirmed(s32 p0, s32 p1);
s32 License_GetRacePoints(u8 *p0);
void License_AddRacePoints(License *p, u32 add);
s32 License_GetSegaMiles(u8 *p0);
void License_SetSegaMiles(u8 *p0, s32 p1);
void License_AddSegaMiles(u8 *p0, s32 p1);
void License_Delete(u8 *base, u32 idx);
UnkStruct_020159d0 *GameData_ctor(UnkStruct_020159d0 *p, u8 arg);
void FriendRosterAdapter_dtor(void);
BOOL GameData_CheckSave(GameData *p);
s32 GameData_FormatSave(GameData *p);
BOOL GameData_LoadLicenses(GameData *p);
BOOL GameData_SaveLicenses(GameData *p);
BOOL GameData_LoadLicenseData(GameData *p);
BOOL GameData_SaveLicenseData(UnkStruct_Save *p);
s32 SaveBlock_IsDirty(u8 *p0);
BOOL GameData_LoadGhost(GameData *p);
BOOL GameData_SaveGhost(GameData *p);
void GameData_InitLicense(GameData *o, s32 i);
void SaveBlock_SetDirty(u8 *p0);
void GameData_SetLicenseDataDirty(u8 *p0);
void GameData_SetWfcDataDirty(s32 p0);
s32 GameData_IsLicenseSavePending(s32 p0);
s32 GameData_IsWfcDataDirty(s32 p0);
s32 GameData_ClearLicenseSavePending(s32 p0);
s32 GameData_ClearWfcDataDirty(s32 p0);
void GameData_ResetLicenseData(GameData *o);
void GameData_ResetRaceSetup(UnkStruct_02015f1c *p);
void GameData_UnlockEverything(GameData *p);
void GameData_UnlockAllRacers(u8 *p);
void GameData_UnlockAllTracks(GameData *p);
void GameData_UnlockAllMissions(u8 *p);
void GameData_UnlockAllMusic(GameData *p);
void GameData_UnlockAllCups(u8 *p);
void GameData_SetCheatSegaMiles(s32 p0);
void GameData_UnlockAllChallenges(GameData *o);
s32 SaveBlock_deletingDtor(s32 p0);
void SaveBlock_ClearDirty(u8 *p0);
s32 SaveBlock_GetSize(u8 *p0);
s32 SaveBlock_GetData(u8 *p0);
void SaveBlock_dtor(void);
void FriendRosterAdapter_UpdateFriend(UnkStruct_0201657c *p, u32 idx, BOOL f);
void FriendRosterAdapter_MergeFriend(FriendRosterAdapter *p, u32 a, u32 b);
s32 FriendRosterAdapter_GetFriendData(u8 *p0, s32 p1);
s64 FriendRosterAdapter_GetFriendKey(UnkObj_02016684 *o);
s32 FriendRosterAdapter_GetUserData(u8 *p0);
s32 FriendRosterAdapter_AddFriend(u8 *p0, s32 p1, s32 p2, s32 p3);
s32 FriendRosterAdapter_deletingDtor(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SAVE_GAMEDATA_H */
