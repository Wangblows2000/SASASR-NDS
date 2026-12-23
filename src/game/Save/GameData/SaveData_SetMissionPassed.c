// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Sub_02014464 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void Refresh();
};

struct G_02014464 {
    u8 pad0[8];
    Sub_02014464 *f8;
    u8 padc[0xb08 - 0xc];
    s32 fb08;
    u8 padb0c[0x1410 - 0xb0c];
    u8 f1410;
};

struct Save_02014464 {
    u8 pad0[6];
    u8 ranks[0x37];
    u8 bits[7];
};

extern "C" {
extern G_02014464 *gGameData;
extern u8 sNewChallenges[];
void SaveData_CheckAllChallenges(Save_02014464 *o);
void SaveData_SetMissionPassed(Save_02014464 *o, s32 idx);
}

static inline void Dirty_02014464(void)
{
    if (!gGameData->f1410) {
        gGameData->f8->Refresh();
    }
}

static inline BOOL IsSet_02014464(Save_02014464 *o, s32 i)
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

static inline s32 Count_02014464(Save_02014464 *o)
{
    s32 n = 0;
    s32 i;
    for (i = 0; i < 50; i++) {
        if (IsSet_02014464(o, i)) {
            n++;
        }
    }
    return n;
}

static inline s32 CountB_02014464(Save_02014464 *o)
{
    s32 i;
    s32 n = 0;
    for (i = 0; i < 50; i++) {
        if (IsSet_02014464(o, i)) {
            n++;
        }
    }
    return n;
}

static inline void Check3_02014464(Save_02014464 *o)
{
    if (CountB_02014464(o) == 49 && gGameData->fb08 != 0x10 && !(u8)((o->bits[5] >> 7) & 1)) {
        sNewChallenges[5] |= 1;
        o->bits[5] |= 0x80;
        Dirty_02014464();
        SaveData_CheckAllChallenges(o);
    }
}

static inline void Check2_02014464(Save_02014464 *o)
{
    if (CountB_02014464(o) == 49 && gGameData->fb08 != 0x10 && !(u8)((o->bits[5] >> 7) & 1)) {
        sNewChallenges[5] |= 1;
        o->bits[5] |= 0x80;
        Dirty_02014464();
        Check3_02014464(o);
    }
}

static inline void Check1_02014464(Save_02014464 *o)
{
    if (Count_02014464(o) == 49 && gGameData->fb08 != 0x10 && !(u8)((o->bits[5] >> 7) & 1)) {
        sNewChallenges[5] |= 1;
        o->bits[5] |= 0x80;
        Dirty_02014464();
        Check2_02014464(o);
    }
}

static inline BOOL IsSkip_02014464(s32 i)
{
    if (i == 9 || i == 18 || i == 26 || i == 33 || i == 39 || i == 44 || i == 48 || i == 51 ||
        i == 53 || i == 54) {
        return TRUE;
    }
    return FALSE;
}

static inline BOOL Flag_02014464(Save_02014464 *o, s32 i)
{
    if (i < 0x37) {
        return (o->ranks[i] & 2) ? TRUE : FALSE;
    }
    return FALSE;
}

#pragma thumb on

void SaveData_SetMissionPassed(Save_02014464 *o, s32 idx)
{
    BOOL allA;
    BOOL allB;
    s32 i;

    if (idx >= 0x37) {
        return;
    }
    o->ranks[idx] |= 2;
    Dirty_02014464();
    allA = TRUE;
    allB = TRUE;
    for (i = 0; i < 0x37; i++) {
        if (!Flag_02014464(o, i)) {
            if (IsSkip_02014464(i)) {
                allA = FALSE;
            } else {
                allB = FALSE;
            }
        }
    }
    if (allA && gGameData->fb08 != 0x10 && !(u8)(o->bits[2] & 1)) {
        sNewChallenges[2] |= 0x80;
        o->bits[2] |= 1;
        Dirty_02014464();
        Check1_02014464(o);
    }
    if (allB && gGameData->fb08 != 0x10 && !(u8)((o->bits[1] >> 7) & 1)) {
        sNewChallenges[1] |= 1;
        o->bits[1] |= 0x80;
        Dirty_02014464();
        Check1_02014464(o);
    }
}

#pragma thumb reset
