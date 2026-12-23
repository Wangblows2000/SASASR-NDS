// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#ifdef PLATFORM_DC
#include "local_session.h"
#endif
#include "game/Results/RaceResults.h"
#include "game/Menu/ScriptRace.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/string.h"

typedef struct UnkEnt_0201fecc UnkEnt_0201fecc;
typedef struct UnkObj_020200d4_RaceResults_AccumulateRace UnkObj_020200d4_RaceResults_AccumulateRace;
typedef struct UnkSet_0201fecc UnkSet_0201fecc;

struct UnkEnt_0201fecc {
    s32 val;
    s32 c;
    s32 res;
    u8 padc[0x18 - 0xc];
    s32 f18;
    u8 pad1c[4];
};

struct UnkSet_0201fecc {
    u32 count;
    u8 pad4[4];
    UnkEnt_0201fecc ents[1];
};

#pragma thumb on

static inline BOOL IsMode12_0201fecc(void) {
    switch (*(s32 *)((*(u8 * *)&gGameData) + 0xb08)) {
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
    switch (*(s32 *)((*(u8 * *)&gGameData) + 0xb08)) {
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
    n = *(u32 *)((*(u8 * *)&gRace) + 0x774);
    s = &(*(UnkSet_0201fecc *)&gRaceResults->current);

    idx = GetF18_0201fecc(s, 0);
    if (IsMode12_0201fecc()) {
        u8 *e = ((u8 * (*)(u8 *, s32))Race_FindRacerByNetPlayer)((*(u8 * *)&gRace), idx);
        idx = e != 0 ? *(u32 *)(e + 0x69c) : 0;
    }
    SetVal_0201fecc(s, 0, *(s32 *)(((u8 * *)gRacers)[idx] + 0xaa8));
    j = 1;
    for (i = 0; i < n; i++) {
        if (i != idx) {
            SetVal_0201fecc(s, j++, *(s32 *)(((u8 * *)gRacers)[i] + 0xaa8));
        }
    }
    if ((u32)(*(s32 *)((*(u8 * *)&gGameData) + 0xb08) - 13) <= 1) {
        ResultList_RankByLongestTime((UnkList_0201fb68 *)s);
    } else {
        ResultList_RankByShortestTime((UnkList_0201fb08 *)s);
    }
    for (i = 0; i < s->count; i++) {
        s->ents[i].res = RaceResults_GetPointsForRank(s->count, s->ents[i].c);
    }
    {
#ifdef PLATFORM_DC
        if (LocalSession_BestHuman()) idx = 1;
#endif
        s32 v = *(s32 *)(((u8 * *)gRacers)[idx] + 0x7b8) >> 12;
        v += *(s32 *)(p + 0x344);
        *(s32 *)(p + 0x344) = v;
    }
    if (!IsMode15_0201fecc()) {
        RaceResults_AccumulateRace((UnkObj_020200d4_RaceResults_AccumulateRace *)gRaceResults, arg);
    }
}

struct UnkEntry_02020020 {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u8 f10;
    char name[11];
    s32 f1c;

    void SetName(const char *s) {
        s32 n = strlen(s);
        if (n > 10) {
            n = 10;
        } else if (n == 0) {
            name[0] = 0;
            return;
        }
        memcpy(name, s, n);
        name[n] = 0;
    }
    void Reset() {
        f10 = 0;
        f8 = 0;
        f4 = 0;
        fc = 0;
        f0 = 0;
        SetName(data_02104fa4);
        f1c = 0;
    }
};

struct UnkGroup_02020020 {
    u32 f0;
    UnkEntry_02020020 e[6];

    void Reset() {
        u32 i;
        for (i = 0; i < 6; i++) {
            e[i].Reset();
        }
        f0 = 0;
    }
};

struct UnkStruct_02020020 {
    u8 pad0[0x24];
    UnkGroup_02020020 g[4];
    u32 f334;
    u32 f338;
    u32 f33c;
    u32 f340;
    u32 f344;
    u32 f348;
    u8 f34c;
    u8 f34d;
    u8 f34e;

    void ResetFirst() {
        g[0].Reset();
        f33c++;
    }
};

extern "C" void RaceResults_Reset(UnkStruct_02020020 *p) {
    u32 i;
    p->f33c = 0;
    p->f344 = 0;
    p->f348 = 0;
    p->f338 = 0;
    p->f334 = 0;
    p->f34e = 0;
    for (i = 0; i < 4; i++) {
        p->g[i].Reset();
    }
}

#pragma thumb reset

