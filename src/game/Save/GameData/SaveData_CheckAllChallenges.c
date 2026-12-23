// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Sub_02014e64 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void Refresh();
};

struct G_02014e64 {
    u8 pad0[8];
    Sub_02014e64 *f8;
    u8 padc[0xb08 - 0xc];
    s32 fb08;
    u8 padb0c[0x1410 - 0xb0c];
    u8 f1410;
};

struct Save_02014e64 {
    u8 pad0[0x3d];
    u8 bits[5];
    u8 pad42[0x42 - 0x42];
    u8 f42;
};

struct Flags_02014e64 {
    u8 pad0[5];
    u8 f5;
};

extern "C" {
extern G_02014e64 *gGameData;
extern Flags_02014e64 sNewChallenges;
s32 SaveData_CountChallenges(Save_02014e64 *o);
BOOL SaveData_IsChallengeUnlocked(Save_02014e64 *o, s32 id);
void SaveData_SetChallengeNew(s32 id, s32 v);
void SaveData_SetBit(Save_02014e64 *o, s32 id, u8 *bits);
void SaveData_UnlockChallenge(Save_02014e64 *o, s32 id);
void SaveData_CheckAllChallenges(Save_02014e64 *o);
}

static inline BOOL IsSet_02014e64(Save_02014e64 *o, s32 i)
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

#pragma thumb on

void SaveData_CheckAllChallenges(Save_02014e64 *o)
{
    s32 i;
    s32 n = 0;

    for (i = 0; i < 50; i++) {
        if (IsSet_02014e64(o, i)) {
            n++;
        }
    }
    if (n == 49 && gGameData->fb08 != 0x10 && !(u8)((o->f42 >> 7) & 1)) {
        sNewChallenges.f5 |= 1;
        o->f42 |= 0x80;
        if (!gGameData->f1410) {
            gGameData->f8->Refresh();
        }
        if (SaveData_CountChallenges(o) == 49 && gGameData->fb08 != 0x10 && !SaveData_IsChallengeUnlocked(o, 47)) {
            SaveData_SetChallengeNew(47, 1);
            SaveData_SetBit(o, 47, o->bits);
            if (!gGameData->f1410) {
                gGameData->f8->Refresh();
            }
            if (SaveData_CountChallenges(o) == 49) {
                SaveData_UnlockChallenge(o, 47);
            }
        }
    }
}

#pragma thumb reset
