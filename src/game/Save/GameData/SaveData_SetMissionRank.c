// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Sub_02013504 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void Refresh();
};

struct G_02013504 {
    u8 pad0[8];
    Sub_02013504 *f8;
    u8 padc[0xb08 - 0xc];
    s32 fb08;
    u8 padb0c[0x1410 - 0xb0c];
    u8 f1410;
};

struct Save_02013504 {
    u8 pad0[6];
    u8 ranks[0x37];
    u8 bits[7];
};

extern "C" {
extern G_02013504 *gGameData;
extern u8 sNewChallenges[];
void SaveData_CheckAllChallenges(Save_02013504 *o);
void SaveData_SetMissionRank(Save_02013504 *o, s32 idx, u32 val);
}

static inline void Dirty_02013504(void)
{
    if (!gGameData->f1410) {
        gGameData->f8->Refresh();
    }
}

static inline BOOL IsSet_02013504(Save_02013504 *o, s32 i)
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

static inline s32 Count_02013504(Save_02013504 *o)
{
    s32 n = 0;
    s32 i;
    for (i = 0; i < 50; i++) {
        if (IsSet_02013504(o, i)) {
            n++;
        }
    }
    return n;
}

static inline s32 CountB_02013504(Save_02013504 *o)
{
    s32 i;
    s32 n = 0;
    for (i = 0; i < 50; i++) {
        if (IsSet_02013504(o, i)) {
            n++;
        }
    }
    return n;
}

static inline void Check3_02013504(Save_02013504 *o)
{
    if (CountB_02013504(o) == 49 && gGameData->fb08 != 0x10 && !(u8)((o->bits[5] >> 7) & 1)) {
        sNewChallenges[5] |= 1;
        o->bits[5] |= 0x80;
        Dirty_02013504();
        SaveData_CheckAllChallenges(o);
    }
}

static inline void Check2_02013504(Save_02013504 *o)
{
    if (CountB_02013504(o) == 49 && gGameData->fb08 != 0x10 && !(u8)((o->bits[5] >> 7) & 1)) {
        sNewChallenges[5] |= 1;
        o->bits[5] |= 0x80;
        Dirty_02013504();
        Check3_02013504(o);
    }
}

static inline void Check1_02013504(Save_02013504 *o)
{
    if (Count_02013504(o) == 49 && gGameData->fb08 != 0x10 && !(u8)((o->bits[5] >> 7) & 1)) {
        sNewChallenges[5] |= 1;
        o->bits[5] |= 0x80;
        Dirty_02013504();
        Check2_02013504(o);
    }
}

static inline BOOL IsSkip_02013504(s32 i)
{
    if (i == 9 || i == 18 || i == 26 || i == 33 || i == 39 || i == 44 || i == 48 || i == 51 ||
        i == 53 || i == 54) {
        return TRUE;
    }
    return FALSE;
}

static inline u32 Rank_02013504(Save_02013504 *o, s32 i)
{
    if (i < 0x37) {
        return (u8)(o->ranks[i] >> 3);
    }
    return 0;
}

static inline void SetRank_02013504(Save_02013504 *o, s32 idx, u32 val)
{
    u8 old = o->ranks[idx];
    o->ranks[idx] = (u8)((val << 3) | (old & ~0xf8));
    if (old != *(volatile u8 *)&o->ranks[idx]) {
        Dirty_02013504();
    }
}

#pragma thumb on

void SaveData_SetMissionRank(Save_02013504 *o, s32 idx, u32 val)
{
    BOOL all;
    s32 i;

    if (val > 10) {
        val = 10;
    }
    if (idx >= 0x37) {
        return;
    }
    SetRank_02013504(o, idx, val);
    if (val == 10 && gGameData->fb08 != 0x10 && !(u8)((o->bits[1] >> 6) & 1)) {
        sNewChallenges[1] |= 2;
        o->bits[1] |= 0x40;
        Dirty_02013504();
        Check1_02013504(o);
    }
    all = TRUE;
    for (i = 0; i < 0x37; i++) {
        if (IsSkip_02013504(i)) {
            continue;
        }
        if (Rank_02013504(o, i) < 10) {
            all = FALSE;
            break;
        }
    }
    if (all && gGameData->fb08 != 0x10 && !(u8)((o->bits[2] >> 1) & 1)) {
        sNewChallenges[2] |= 0x40;
        o->bits[2] |= 2;
        Dirty_02013504();
        Check1_02013504(o);
    }
}

#pragma thumb reset
