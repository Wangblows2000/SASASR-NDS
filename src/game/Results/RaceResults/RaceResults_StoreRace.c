#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 val;
    s32 c;
    s32 res;
    u8 padc[0x18 - 0xc];
    s32 f18;
    u8 pad1c[4];
} UnkEnt_0201fecc;

typedef struct {
    u32 count;
    u8 pad4[4];
    UnkEnt_0201fecc ents[1];
} UnkSet_0201fecc;

typedef struct {
    u8 pad0[0x24];
    UnkSet_0201fecc set;
} UnkG_0201fecc;

extern u8 *gRace;
extern u8 *gGameData;
extern u8 *gRacers[];
extern UnkG_0201fecc *gRaceResults;

u8 *Race_FindRacerByNetPlayer(u8 *);
void ResultList_RankByLongestTime(UnkSet_0201fecc *);
void ResultList_RankByShortestTime(UnkSet_0201fecc *);
s32 RaceResults_GetPointsForRank(u32, s32);
void RaceResults_AccumulateRace(UnkG_0201fecc *, s32);

static inline BOOL IsMode12_0201fecc(void) {
    switch (*(s32 *)(gGameData + 0xb08)) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 16:
        return FALSE;
    case 12:
    case 13:
    case 14:
    case 15:
        return TRUE;
    }
    return FALSE;
}

static inline s32 GetF18_0201fecc(UnkSet_0201fecc *s, u32 i) {
    if (i < s->count) {
        return s->ents[i].f18;
    }
    return 0;
}

static inline void SetVal_0201fecc(UnkSet_0201fecc *s, u32 i, s32 v) {
    if (i < s->count) {
        s->ents[i].val = v;
    }
}

static inline BOOL IsMode15_0201fecc(void) {
    switch (*(s32 *)(gGameData + 0xb08)) {
    case 15:
        return TRUE;
    }
    return FALSE;
}

/* arg is a one-byte flag: a word-sized one is spilled after the first load */
void RaceResults_StoreRace(u8 *p, u8 arg) {
    u32 n;
    UnkSet_0201fecc *s;
    u32 idx;
    u32 j;
    u32 i;
    n = *(u32 *)(gRace + 0x774);
    s = &gRaceResults->set;

    idx = GetF18_0201fecc(s, 0);
    if (IsMode12_0201fecc()) {
        u8 *e = Race_FindRacerByNetPlayer(gRace);
        idx = e != 0 ? *(u32 *)(e + 0x69c) : 0;
    }
    SetVal_0201fecc(s, 0, *(s32 *)(gRacers[idx] + 0xaa8));
    j = 1;
    for (i = 0; i < n; i++) {
        if (i != idx) {
            SetVal_0201fecc(s, j++, *(s32 *)(gRacers[i] + 0xaa8));
        }
    }
    if ((u32)(*(s32 *)(gGameData + 0xb08) - 13) <= 1) {
        ResultList_RankByLongestTime(s);
    } else {
        ResultList_RankByShortestTime(s);
    }
    for (i = 0; i < s->count; i++) {
        s->ents[i].res = RaceResults_GetPointsForRank(s->count, s->ents[i].c);
    }
    {
        s32 v = *(s32 *)(gRacers[idx] + 0x7b8) >> 12;
        v += *(s32 *)(p + 0x344);
        *(s32 *)(p + 0x344) = v;
    }
    if (!IsMode15_0201fecc()) {
        RaceResults_AccumulateRace(gRaceResults, arg);
    }
}

#pragma thumb reset
