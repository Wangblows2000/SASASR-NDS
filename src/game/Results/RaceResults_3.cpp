// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Results/RaceResults.h"
#include "game/Race/GameMode.h"
#include "game/Save/GameData.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/string.h"

#pragma thumb on

struct UnkEntry_0202069c {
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

struct UnkGroup_0202069c {
    u32 f0;
    UnkEntry_0202069c e[6];

    void Reset() {
        u32 i;
        for (i = 0; i < 6; i++) {
            e[i].Reset();
        }
        f0 = 0;
    }
};

struct UnkStruct_0202069c_RaceResults_NextRace {
    u8 pad0[0x24];
    UnkGroup_0202069c g[4];
    u32 f334;
    u32 f338;
    u32 f33c;
};

extern "C" u32 RaceResults_NextRace(UnkStruct_0202069c_RaceResults_NextRace *p) {
    p->g[0].Reset();
    return ++p->f33c;
}

void RaceResults_SetCup(s32 p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x340) = p1;
}

s32 RaceResults_GetCup(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x340);
}

s32 RaceResults_GetRaceIndex(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x33c);
}

s32 RaceResults_GetCurrent(s32 p0) {
    return (s32)((u8 *)p0 + 0x24);
}

s32 RaceResults_GetPrevious(s32 p0) {
    return (s32)((u8 *)p0 + 0xe8);
}

s32 RaceResults_GetStandingChange(s32 p0, s32 p1) {
    if ((u32)*(u32 *)((u8 *)p0 + 0x33c) < (u32)1) {
        return 0;
    }
    s32 v0;
    if ((u32)(s32)p1 < (u32)*(u32 *)((u8 *)p0 + 0x1ac)) {
        v0 = *(u32 *)((u8 *)((s32)p0 + ((s32)p1 << 5)) + 0x1b8);
    } else {
        v0 = 0;
    }
    s32 v1 = (s32)p0;
    if ((u32)(s32)p1 < (u32)*(u32 *)((u8 *)p0 + 0x270)) {
        v1 = *(u32 *)((u8 *)(v1 + ((s32)p1 << 5)) + 0x27c);
    } else {
        v1 = 0;
    }
    return (v0 - v1);
}

s32 RaceResults_GetStandingRank(s32 p0, s32 p1) {
    if ((u32)(s32)p1 < (u32)*(u32 *)((u8 *)p0 + 0x1ac)) {
        return *(u32 *)((u8 *)((s32)p0 + ((s32)p1 << 5)) + 0x1b8);
    }
    return 0;
}

s32 RaceResults_GetStandingWinRank(s32 p0, s32 p1) {
    s32 v0 = (s32)p1;
    if ((u32)(s32)p1 < (u32)*(u32 *)((u8 *)p0 + 0x1ac)) {
        v0 = *(u32 *)((u8 *)((s32)p0 + (v0 << 5)) + 0x1cc);
    } else {
        v0 = 0;
    }
    return RaceResults_GetWinRank((RaceResults *)p0, v0);
}

s32 RaceResults_GetStandingPoints(s32 p0, s32 p1) {
    if ((u32)(s32)p1 < (u32)*(u32 *)((u8 *)p0 + 0x1ac)) {
        return *(u32 *)((u8 *)((s32)p0 + ((s32)p1 << 5)) + 0x1bc);
    }
    return 0;
}

s32 RaceResults_GetStandingCharacter(s32 p0, s32 p1) {
    if ((u32)(s32)p1 < (u32)*(u32 *)((u8 *)p0 + 0x1ac)) {
        return *(u32 *)((u8 *)((s32)p0 + ((s32)p1 << 5)) + 0x1b0);
    }
    return 0;
}

s32 RaceResults_GetStandingCount(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x1ac);
}

s32 RaceResults_IsGrandPrix(s32 p0) {
    if (*(u32 *)((u8 *)p0 + 0x338) == 4) {
        if (*(u32 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0xb08) == 0) {
            return 1;
        }
    }
    return 0;
}

s32 RaceResults_GetDistance(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x344);
}

s32 RaceResults_GetRivalsBeaten(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x348);
}

#pragma thumb reset

/* 4 (id, value) pairs + enable flag (used by RaceResults_AddWinPlayer..RaceResults_AddWin). */

/* Layout used by RaceResults_ctor / RaceResults_Reset / RaceResults_NextRace. */

#pragma thumb on

static inline u8 GetFlag_02020820(ResultList *g, u32 i) {
    if (i < g->count) {
        return g->entries[i].isFinished;
    }
    return 0;
}

static inline u32 GetF8_02020820(ResultList *g, u32 i) {
    if (i < g->count) {
        return g->entries[i].rank;
    }
    return 0;
}

u32 RaceResults_GetCupBonus(UnkStruct_0201fc08_RaceResults_GetCupBonus *p) {
    if (p->f33c < 3) {
        return 0;
    }
    if (!GetFlag_02020820(&p->g[0], 0)) {
        return 0;
    }
    if (GetF8_02020820(&p->g[2], 0) != 0) {
        return 0;
    }
    if (SaveData_IsCupBonusAwarded((s32)((*(u8 * *)&gGameData) + 0x174), p->f340)) {
        return 0;
    }
    if (p->f340 < 2) {
        return 250;
    }
    if (p->f340 < 4) {
        return 500;
    }
    return 750;
}

void RaceResults_SetOpponentName(RaceResults *p, UnkBlob_020208a0 *src) {
    (*(UnkBlob_020208a0 *)&p->opponentName) = *src;
    p->opponentNameEnd = 0;
}

s32 RaceResults_GetOpponentName(s32 p0) {
    return (s32)((u8 *)p0 + 0x350);
}

#pragma thumb reset

