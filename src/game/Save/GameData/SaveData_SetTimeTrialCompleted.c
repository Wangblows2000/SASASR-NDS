// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Sub_020148f0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void Refresh();
};

struct G_020148f0 {
    u8 pad0[8];
    Sub_020148f0 *f8;
    u8 padc[0xb08 - 0xc];
    s32 fb08;
    u8 padb0c[0x1410 - 0xb0c];
    u8 f1410;
};

struct Save_020148f0 {
    u8 pad0[6];
    u8 ranks[0x37];
    u8 bits[7];
    u8 pad44[0x53 - 0x44];
    u8 m[3];
};

extern "C" {
extern G_020148f0 *gGameData;
extern u8 sNewChallenges[];
void SaveData_CheckAllChallenges(Save_020148f0 *o);
BOOL SaveData_SetTimeTrialCompleted(Save_020148f0 *o, u32 idx);
}

static inline void Dirty_020148f0(void)
{
    if (!gGameData->f1410) {
        gGameData->f8->Refresh();
    }
}

static inline BOOL IsSet_020148f0(Save_020148f0 *o, s32 i)
{
    if (i < 50) {
        if ((u8)((o->bits[(u32)i >> 3] >> (i & 7)) & 1)) {
            return TRUE;
        } else {
            return FALSE;
        }
    }
    return FALSE;
}

static inline s32 Count_020148f0(Save_020148f0 *o)
{
    s32 n = 0;
    s32 i;
    for (i = 0; i < 50; i++) {
        if (IsSet_020148f0(o, i)) {
            n++;
        }
    }
    return n;
}

static inline s32 CountB_020148f0(Save_020148f0 *o)
{
    s32 i;
    s32 n = 0;
    for (i = 0; i < 50; i++) {
        if (IsSet_020148f0(o, i)) {
            n++;
        }
    }
    return n;
}

static inline void Check3_020148f0(Save_020148f0 *o)
{
    if (Count_020148f0(o) == 49 && gGameData->fb08 != 0x10 && !(u8)((o->bits[5] >> 7) & 1)) {
        sNewChallenges[5] |= 1;
        o->bits[5] |= 0x80;
        Dirty_020148f0();
        SaveData_CheckAllChallenges(o);
    }
}

static inline void Check2_020148f0(Save_020148f0 *o)
{
    if (Count_020148f0(o) == 49 && gGameData->fb08 != 0x10 && !(u8)((o->bits[5] >> 7) & 1)) {
        sNewChallenges[5] |= 1;
        o->bits[5] |= 0x80;
        Dirty_020148f0();
        Check3_020148f0(o);
    }
}

static inline void Check1_020148f0(Save_020148f0 *o)
{
    if (CountB_020148f0(o) == 49 && gGameData->fb08 != 0x10 && !(u8)((o->bits[5] >> 7) & 1)) {
        sNewChallenges[5] |= 1;
        o->bits[5] |= 0x80;
        Dirty_020148f0();
        Check2_020148f0(o);
    }
}

static inline BOOL Any_020148f0(Save_020148f0 *o)
{
    u8 i;
    for (i = 0; i < 24; i++) {
        if ((u8)((o->m[(u32)i >> 3] >> (i & 7)) & 1)) {
            return TRUE;
        }
    }
    return FALSE;
}

static inline BOOL All_020148f0(Save_020148f0 *o)
{
    u8 i;
    for (i = 0; i < 24; i++) {
        if (!(u8)((o->m[(u32)i >> 3] >> (i & 7)) & 1)) {
            return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb on

BOOL SaveData_SetTimeTrialCompleted(Save_020148f0 *o, u32 idx)
{
    if (idx >= 24) {
        return FALSE;
    }
    o->m[idx >> 3] |= (u8)(1 << (idx & 7));
    Dirty_020148f0();
    if (Any_020148f0(o) && gGameData->fb08 != 0x10 && !(u8)((o->bits[1] >> 2) & 1)) {
        sNewChallenges[1] |= 0x20;
        o->bits[1] |= 4;
        Dirty_020148f0();
        Check1_020148f0(o);
    }
    if (All_020148f0(o) && gGameData->fb08 != 0x10 && !(u8)((o->bits[1] >> 3) & 1)) {
        sNewChallenges[1] |= 0x10;
        o->bits[1] |= 8;
        Dirty_020148f0();
        Check1_020148f0(o);
    }
    return TRUE;
}

#pragma thumb reset
