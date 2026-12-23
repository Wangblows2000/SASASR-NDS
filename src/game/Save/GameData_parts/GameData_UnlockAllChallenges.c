// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "base.h"

typedef struct DWCFriendData DWCFriendData;
typedef struct DWCUserData DWCUserData;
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
typedef struct TrackRecord TrackRecord;
typedef struct TrackTimes TrackTimes;

#define LICENSE_COUNT        3

#define CUP_COUNT            6      /* Chao, Graffiti, Egg, Horror, Samba, Monkey */

#define MISSION_COUNT        55     /* 0x37 */

#define CHARACTER_COUNT      20     /* 0x14 */

#define TRACK_COUNT          24     /* 0x18: 8 environments * 3 difficulties */

#define FRIEND_COUNT         64

struct DWCFriendData {
    /* 000 */ u32 word0;  /* bits 0..10 high part of the user id, bits 11..31 flags */
    /* 004 */ u32 word1;  /* type 1: low part of the user id; type 2: friend key low; type 3: profile id */
    /* 008 */ u32 word2;  /* type 1: player id; type 2: friend key high */
};

struct DWCUserData {
    /* 000 */ u32 size;  /* 0x40 */
    /* 004 */ DWCFriendData tempLoginId;  /* type 1, made at creation */
    /* 010 */ DWCFriendData loginId;  /* type 1 after the first login, else type 0 */
    /* 01c */ s32 gsProfileId;  /* 0 before the first login */
    /* 020 */ u32 flags;  /* bit 0 dirty: must be saved */
    /* 024 */ u32 gameCode;  /* four letters, first in the high byte */
    /* 028 */ u32 reserved[5];
    /* 03c */ u32 crc;  /* CRC32 (edb88320h) of the first 3ch bytes */
};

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

struct SaveBlock {
    /* 000 */ void *vtable;
    /* 004 */ void *data;
    /* 008 */ u32 size;
    /* 00c */ u8 isDirty;
    /* 00d */ u8 pad_d[3];
};

#pragma always_inline on
/* w75: save-data unlock helpers (TU 0x0201300c-0x0201506c inlines them into each other). */

struct W75Sub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void Refresh();
};

struct W75G_GameData_UnlockAllChallenges {
    u8 pad0[8];
    W75Sub *f8;
    u8 padc[0xb08 - 0xc];
    s32 fb08;
    u8 padb0c[0x1410 - 0xb0c];
    u8 f1410;
};

extern "C" {
extern W75G_GameData_UnlockAllChallenges *gGameData;
extern u8 sNewChallenges[];
void SaveData_SetChallengeNew(s32 id, s32 v);
void SaveData_CheckAllChallenges(SaveData *o);
}

static inline void W75_Dirty(void)
{
    if (!gGameData->f1410) {
        gGameData->f8->Refresh();
    }
}

static inline BOOL W75_IsSet(SaveData *o, s32 i)
{
    if (i < 50) {
        if ((u8)((o->challenges[(u32)i >> 3] >> (i & 7)) & 1)) {
            return TRUE;
        } else {
            return FALSE;
        }
    }
    return FALSE;
}

static inline u8 W75_Bit(SaveData *o, s32 i)
{
    return (u8)((o->challenges[(u32)i >> 3] >> (i & 7)) & 1);
}

static inline void W75_SetData(s32 i)
{
    if (i < 50) {
        sNewChallenges[(u32)i >> 3] |= (u8)(0x80 >> (i & 7));
    }
}

static inline void W75_SetBit(SaveData *o, s32 i, u8 *bits)
{
    bits[(u32)i >> 3] |= (u8)(1 << (i & 7));
}

static inline s32 W75_Count(SaveData *o)
{
    s32 i;
    s32 n = 0;
    for (i = 0; i < 50; i++) {
        if (W75_IsSet(o, i)) {
            n++;
        }
    }
    return n;
}

static inline s32 W75_Count2(SaveData *o)
{
    s32 n = 0;
    s32 i;
    for (i = 0; i < 50; i++) {
        if (W75_IsSet(o, i)) {
            n++;
        }
    }
    return n;
}

/* depth 3: leaf calls */
static inline void W75_Unlock3(SaveData *o, s32 i)
{
    if (gGameData->fb08 == 0x10 && i != 0x1f) {
        return;
    }
    if (i < 50 && !W75_Bit(o, i)) {
        SaveData_SetChallengeNew(i, 1);
        W75_SetBit(o, i, o->challenges);
        W75_Dirty();
        SaveData_CheckAllChallenges(o);
    }
}

static inline void W75_Unlock2(SaveData *o, s32 i)
{
    if (gGameData->fb08 == 0x10 && i != 0x1f) {
        return;
    }
    if (i < 50 && !W75_Bit(o, i)) {
        W75_SetData(i);
        W75_SetBit(o, i, o->challenges);
        W75_Dirty();
        if (W75_Count2(o) == 49) {
            W75_Unlock3(o, 47);
        }
    }
}

static inline void W75_Unlock1(SaveData *o, s32 i)
{
    if (gGameData->fb08 == 0x10 && i != 0x1f) {
        return;
    }
    if (i < 50 && !W75_Bit(o, i)) {
        W75_SetData(i);
        W75_SetBit(o, i, o->challenges);
        W75_Dirty();
        if (W75_Count2(o) == 49) {
            W75_Unlock2(o, 47);
        }
    }
}

/* chain used when Unlock itself is inlined (GameData_UnlockAllChallenges) */
static inline void W75_UnlockX3(SaveData *o, s32 i)
{
    if (gGameData->fb08 == 0x10 && i != 0x1f) {
        return;
    }
    if (i < 50 && !W75_Bit(o, i)) {
        W75_SetData(i);
        W75_SetBit(o, i, o->challenges);
        W75_Dirty();
        SaveData_CheckAllChallenges(o);
    }
}

static inline void W75_UnlockX2(SaveData *o, s32 i)
{
    if (gGameData->fb08 == 0x10 && i != 0x1f) {
        return;
    }
    if (i < 50 && !W75_Bit(o, i)) {
        W75_SetData(i);
        W75_SetBit(o, i, o->challenges);
        W75_Dirty();
        if (W75_Count(o) == 49) {
            W75_UnlockX3(o, 47);
        }
    }
}

static inline void W75_UnlockX1(SaveData *o, s32 i)
{
    if (gGameData->fb08 == 0x10 && i != 0x1f) {
        return;
    }
    if (i < 50 && !W75_Bit(o, i)) {
        W75_SetData(i);
        W75_SetBit(o, i, o->challenges);
        W75_Dirty();
        if (W75_Count(o) == 49) {
            W75_UnlockX2(o, 47);
        }
    }
}

static inline void W75_UnlockX0(SaveData *o, s32 i)
{
    if (gGameData->fb08 == 0x10 && i != 0x1f) {
        return;
    }
    if (i < 50 && !W75_IsSet(o, i)) {
        W75_SetData(i);
        W75_SetBit(o, i, o->challenges);
        W75_Dirty();
        if (W75_Count2(o) == 49) {
            W75_UnlockX1(o, 47);
        }
    }
}

/* completes the header's u8[]: with a known size, stores through it alias the save bits */
extern "C" u8 sNewChallenges[8];

/* sNewChallenges seen through a second declaration: the first-level inline has its
 * own literal-pool word for it, separate from the one the deeper levels share. (The original
 * file defined this global; src/w75/SaveData_UnlockChallenge.c owns the definition here.) */
namespace UnkNs_02016320 {
extern "C" u8 sNewChallenges[8];
}

struct UnkBits_02016320 {
    u8 b[7];
    inline void Set(s32 i) { b[(u32)i >> 3] |= (u8)(1 << (i & 7)); }
};

extern "C" void GameData_UnlockAllChallenges(GameData *o);

static inline void SetData_02016320(s32 i)
{
    if (i < 50) {
        UnkNs_02016320::sNewChallenges[(u32)i >> 3] |= (u8)(0x80 >> (i & 7));
    }
}

static inline void Unlock_02016320(SaveData *o, s32 i)
{
    if (gGameData->fb08 == 0x10 && i != 0x1f) {
        return;
    }
    if (i < 50 && !W75_IsSet(o, i)) {
        SetData_02016320(i);
        ((UnkBits_02016320 *)o->challenges)->Set(i);
        W75_Dirty();
        if (W75_Count2(o) == 49) {
            W75_UnlockX1(o, 47);
        }
    }
}

#pragma thumb on

void GameData_UnlockAllChallenges(GameData *o)
{
    u32 i;

    for (i = 0; i < 50; i++) {
        Unlock_02016320(&o->saveData, i);
    }
}

#pragma thumb reset
