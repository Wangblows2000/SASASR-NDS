// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
// bss: 0x0211498c-0x02114994
#include <nitro/types.h>
#include "base.h"

typedef struct SaveData SaveData;

#define CUP_COUNT            6      /* Chao, Graffiti, Egg, Horror, Samba, Monkey */

#define MISSION_COUNT        55     /* 0x37 */

#define CHARACTER_COUNT      20     /* 0x14 */

#define TRACK_COUNT          24     /* 0x18: 8 environments * 3 difficulties */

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

/* w75: save-data unlock helpers (TU 0x0201300c-0x0201506c inlines them into each other). */

struct W75Sub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void Refresh();
};

struct W75G_SaveData_UnlockChallenge {
    u8 pad0[8];
    W75Sub *f8;
    u8 padc[0xb08 - 0xc];
    s32 fb08;
    u8 padb0c[0x1410 - 0xb0c];
    u8 f1410;
};

extern "C" {
extern W75G_SaveData_UnlockChallenge *gGameData;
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

extern "C" {
u8 sNewChallenges[8] = {0};
}

extern "C" void SaveData_UnlockChallenge(SaveData *o, s32 i);

#pragma thumb on

void SaveData_UnlockChallenge(SaveData *o, s32 i)
{
    if (gGameData->fb08 == 0x10 && i != 0x1f) {
        return;
    }
    if (i < 50 && !W75_IsSet(o, i)) {
        W75_SetData(i);
        W75_SetBit(o, i, o->challenges);
        W75_Dirty();
        if (W75_Count(o) == 49) {
            W75_Unlock1(o, 47);
        }
    }
}

#pragma thumb reset
