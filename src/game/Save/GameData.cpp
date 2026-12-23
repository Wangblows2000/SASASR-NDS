// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Save/GameData.h"
#include "game/Race/GameMode.h"

typedef struct Flags_02012cb4 Flags_02012cb4;

struct Flags_02012cb4 {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
    u8 f6;
};

struct Sub_02012cb4 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void Refresh();
};

struct G_02012cb4_SaveData_Reset {
    u8 pad0[8];
    Sub_02012cb4 *f8;
    u8 padc[0x1410 - 0xc];
    u8 f1410;
};

static inline void Dirty_02012cb4(void)
{
    if (!(*(G_02012cb4_SaveData_Reset * *)&gGameData)->f1410) {
        (*(G_02012cb4_SaveData_Reset * *)&gGameData)->f8->Refresh();
    }
}

/* Same check, with the global's address as a separate expression: if all six
 * uses share one, the loop keeps 0x1410 in r7 instead of the address. */
static inline void DirtyAddr_02012cb4(void)
{
    G_02012cb4_SaveData_Reset *g = *(G_02012cb4_SaveData_Reset **)(u32)&(*(G_02012cb4_SaveData_Reset * *)&gGameData);
    if (!g->f1410) {
        g->f8->Refresh();
    }
}

static inline void ClearBits_02012cb4(u8 *bits, u32 n)
{
    u32 i;
    u8 *p;
    i = 0;
    p = bits;
    for (; i < n; i++) {
        p[i >> 3] &= (u8)~(1 << (i & 7));
    }
}

static inline void SetBits_02012cb4(u8 *bits, s32 n)
{
    s32 i;
    u8 *p;
    i = 0;
    p = bits;
    for (; i < n; i++) {
        p[(u32)i >> 3] |= (u8)(1 << (i & 7));
    }
}

static inline void Clear3_02012cb4(u8 *b)
{
    u8 *p = b;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
}

static inline void SetBit_02012cb4(u8 *bits, s32 i)
{
    bits[(u32)i >> 3] |= (u8)(1 << (i & 7));
}

#pragma thumb on

void SaveData_Reset(SaveData *o)
{
    s32 k;
    u8 i;

    (*(Flags_02012cb4 *)&sNewChallenges).f0 = 0;
    (*(Flags_02012cb4 *)&sNewChallenges).f1 = 0;
    (*(Flags_02012cb4 *)&sNewChallenges).f2 = 0;
    (*(Flags_02012cb4 *)&sNewChallenges).f3 = 0;
    (*(Flags_02012cb4 *)&sNewChallenges).f4 = 0;
    (*(Flags_02012cb4 *)&sNewChallenges).f5 = 0;
    (*(Flags_02012cb4 *)&sNewChallenges).f6 = 0;
    for (k = 0; k < 6; k++) {
        o->cups[k] = 0;
    }
    for (i = 0; i < 6; i++) {
        o->cups[i] = (o->cups[i] & ~0xfc) | 0x18;
        Dirty_02012cb4();
    }
    for (k = 0; k < 0x37; k++) {
        o->missions[k] = 0;
    }
    ClearBits_02012cb4(o->challenges, 0x32);
    ClearBits_02012cb4(o->ownedRacers, 0x14);
    ClearBits_02012cb4(o->ownedTracks, 0x18);
    ClearBits_02012cb4(o->ownedMusic, 0x18);
    ClearBits_02012cb4(o->playedRacers, 0x14);
    ClearBits_02012cb4(o->playedTracks, 0x18);
    o->missions[0] |= 1;
    DirtyAddr_02012cb4();
    o->missions[1] |= 1;
    DirtyAddr_02012cb4();
    o->missions[2] |= 1;
    DirtyAddr_02012cb4();
    o->cups[0] |= 1;
    DirtyAddr_02012cb4();
    SetBits_02012cb4(o->ownedRacers, 8);
    SetBit_02012cb4(o->ownedTracks, 0);
    SetBit_02012cb4(o->ownedTracks, 3);
    SetBit_02012cb4(o->ownedTracks, 6);
    SetBit_02012cb4(o->ownedTracks, 9);
    SetBit_02012cb4(o->ownedTracks, 12);
    SetBit_02012cb4(o->ownedTracks, 15);
    SetBit_02012cb4(o->ownedTracks, 18);
    SetBit_02012cb4(o->ownedTracks, 21);
    SetBit_02012cb4(o->ownedMusic, 0);
    SetBit_02012cb4(o->ownedMusic, 3);
    SetBit_02012cb4(o->ownedMusic, 6);
    SetBit_02012cb4(o->ownedMusic, 9);
    SetBit_02012cb4(o->ownedMusic, 12);
    SetBit_02012cb4(o->ownedMusic, 15);
    SetBit_02012cb4(o->ownedMusic, 18);
    SetBit_02012cb4(o->ownedMusic, 21);
    o->cupsCompleted = 0;
    o->giantEggsDestroyed = 0;
    o->creaturesDestroyed = 0;
    Clear3_02012cb4(o->timeTrialsCompleted);
    Clear3_02012cb4(o->staffTimesBeaten);
    DirtyAddr_02012cb4();
}

s32 SaveData_GetNextNewChallenge(void)
{
    u32 i;
    for (i = 0; i < 7; i++) {
        u8 b = ((u8 *)&sNewChallenges)[i];
        if (b != 0) {
            u8 m = 0x80;
            s32 j = 0;
            do {
                if (m & b)
                    return (i << 3) + j;
                j++;
                m = 0x80 >> j;
            } while (m != 0);
        }
    }
    return -1;
}
#pragma thumb reset

