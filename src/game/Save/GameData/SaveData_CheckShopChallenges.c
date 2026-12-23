// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Sub_02013f18 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void Refresh();
};

struct G_02013f18 {
    u8 pad0[8];
    Sub_02013f18 *f8;
    u8 padc[0xb08 - 0xc];
    s32 fb08;
    u8 padb0c[0x1410 - 0xb0c];
    u8 f1410;
};

struct Save_02013f18 {
    u8 f0[6];
    u8 ranks[0x37];
    u8 bits[7];
    u8 a[3];
    u8 b[3];
    u8 c[3];
};

extern "C" {
extern G_02013f18 *gGameData;
extern u8 sNewChallenges[];
void SaveData_CheckAllChallenges(Save_02013f18 *o);
void SaveData_CheckShopChallenges(Save_02013f18 *o);
}

static inline void Dirty_02013f18(void)
{
    if (!gGameData->f1410) {
        gGameData->f8->Refresh();
    }
}

static inline BOOL IsSet_02013f18(Save_02013f18 *o, s32 i)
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

static inline s32 Count_02013f18(Save_02013f18 *o)
{
    s32 n = 0;
    s32 i;
    for (i = 0; i < 50; i++) {
        if (IsSet_02013f18(o, i)) {
            n++;
        }
    }
    return n;
}

static inline s32 CountB_02013f18(Save_02013f18 *o)
{
    s32 i;
    s32 n = 0;
    for (i = 0; i < 50; i++) {
        if (IsSet_02013f18(o, i)) {
            n++;
        }
    }
    return n;
}

static inline void Check3_02013f18(Save_02013f18 *o)
{
    if (CountB_02013f18(o) == 49 && gGameData->fb08 != 0x10 && !(u8)((o->bits[5] >> 7) & 1)) {
        sNewChallenges[5] |= 1;
        o->bits[5] |= 0x80;
        Dirty_02013f18();
        SaveData_CheckAllChallenges(o);
    }
}

static inline void Check2_02013f18(Save_02013f18 *o)
{
    if (CountB_02013f18(o) == 49 && gGameData->fb08 != 0x10 && !(u8)((o->bits[5] >> 7) & 1)) {
        sNewChallenges[5] |= 1;
        o->bits[5] |= 0x80;
        Dirty_02013f18();
        Check3_02013f18(o);
    }
}

static inline void Check1_02013f18(Save_02013f18 *o)
{
    if (Count_02013f18(o) == 49 && gGameData->fb08 != 0x10 && !(u8)((o->bits[5] >> 7) & 1)) {
        sNewChallenges[5] |= 1;
        o->bits[5] |= 0x80;
        Dirty_02013f18();
        Check2_02013f18(o);
    }
}




#pragma thumb on

void SaveData_CheckShopChallenges(Save_02013f18 *o)
{
    s32 i;

    if (gGameData->fb08 != 0x10 && !(u8)((o->bits[2] >> 6) & 1)) {
        sNewChallenges[2] |= 2;
        o->bits[2] |= 0x40;
        Dirty_02013f18();
        Check1_02013f18(o);
    }
    for (i = 0; i < 20; i++) {
        if (!(u8)((o->a[(u32)i >> 3] >> (i & 7)) & 1)) {
            return;
        }
    }
    for (i = 0; i < 24; i++) {
        if (!(u8)((o->b[(u32)i >> 3] >> (i & 7)) & 1)) {
            return;
        }
    }
    for (i = 0; i < 24; i++) {
        if (!(u8)((o->c[(u32)i >> 3] >> (i & 7)) & 1)) {
            return;
        }
    }
    if (gGameData->fb08 != 0x10 && !(u8)((o->bits[2] >> 7) & 1)) {
        sNewChallenges[2] |= 1;
        o->bits[2] |= 0x80;
        Dirty_02013f18();
        Check1_02013f18(o);
    }
}

#pragma thumb reset
