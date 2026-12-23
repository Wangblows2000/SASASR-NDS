// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "base.h"
#include "game/Save/GameData.h"
#include "engine/Input/Pad.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Network/NetManager.h"
#include "game/Network/NetSession.h"
#include "game/Race/GameMode.h"
#include "game/Save/SaveCard.h"
#include "libs/DWC/base/dwc_account.h"
#include "libs/DWC/friend/dwc_friend.h"
#include "libs/MSL/common/mem.h"
#include "libs/NitroSDK/mi/mi_memory.h"

typedef struct Obj_02006620_SaveCard_VerifyBlock Obj_02006620_SaveCard_VerifyBlock;
typedef struct Obj_02006868_SaveCard_BeginSave Obj_02006868_SaveCard_BeginSave;
typedef struct UnkG_02015e34 UnkG_02015e34;
typedef struct UnkStruct_02006384_Obj UnkStruct_02006384_Obj;
typedef struct UnkStruct_02006724_SaveCard_BeginLoad UnkStruct_02006724_SaveCard_BeginLoad;
typedef struct UnkStruct_020158a8_e UnkStruct_020158a8_e;
typedef struct UnkStruct_0201597c_g UnkStruct_0201597c_g;
typedef struct UnkSub_02015e34 UnkSub_02015e34;

typedef volatile u64 vu64_FriendRoster_FormatFriendKey;

struct UnkSub_02015e34 {
    u8 f0[0x30];
    u8 f30[0x18];
    u8 f48[3];
};

struct UnkG_02015e34 {
    u8 pad0[0x126];
    UnkSub_02015e34 f126;
};

struct UnkStruct_020158a8_e { u8 pad[0x1c]; u8 rank; u8 pad2[3]; };

struct UnkStruct_0201597c_g {
    u8 pad[0x58];
    TrackRecord s1[0x18];
    TrackRecord s2[0x18];
};

extern "C" void *_Znwm(u32 size);

struct Sub_02013504 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void Refresh();
};

struct G_02013504_SaveData_SetMissionRank {
    u8 pad0[8];
    Sub_02013504 *f8;
    u8 padc[0xb08 - 0xc];
    s32 fb08;
    u8 padb0c[0x1410 - 0xb0c];
    u8 f1410;
};

static inline void Dirty_02013504(void)
{
    if (!(*(G_02013504_SaveData_SetMissionRank * *)&gGameData)->f1410) {
        (*(G_02013504_SaveData_SetMissionRank * *)&gGameData)->f8->Refresh();
    }
}

static inline BOOL IsSet_02013504(SaveData *o, s32 i)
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

static inline s32 Count_02013504(SaveData *o)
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

static inline s32 CountB_02013504(SaveData *o)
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

static inline void Check3_02013504(SaveData *o)
{
    if (CountB_02013504(o) == 49 && (*(G_02013504_SaveData_SetMissionRank * *)&gGameData)->fb08 != 0x10 && !(u8)((o->challenges[5] >> 7) & 1)) {
        ((u8 *)&sNewChallenges)[5] |= 1;
        o->challenges[5] |= 0x80;
        Dirty_02013504();
        SaveData_CheckAllChallenges(o);
    }
}

static inline void Check2_02013504(SaveData *o)
{
    if (CountB_02013504(o) == 49 && (*(G_02013504_SaveData_SetMissionRank * *)&gGameData)->fb08 != 0x10 && !(u8)((o->challenges[5] >> 7) & 1)) {
        ((u8 *)&sNewChallenges)[5] |= 1;
        o->challenges[5] |= 0x80;
        Dirty_02013504();
        Check3_02013504(o);
    }
}

static inline void Check1_02013504(SaveData *o)
{
    if (Count_02013504(o) == 49 && (*(G_02013504_SaveData_SetMissionRank * *)&gGameData)->fb08 != 0x10 && !(u8)((o->challenges[5] >> 7) & 1)) {
        ((u8 *)&sNewChallenges)[5] |= 1;
        o->challenges[5] |= 0x80;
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

static inline u32 Rank_02013504(SaveData *o, s32 i)
{
    if (i < 0x37) {
        return (u8)(o->missions[i] >> 3);
    }
    return 0;
}

static inline void SetRank_02013504(SaveData *o, s32 idx, u32 val)
{
    u8 old = o->missions[idx];
    o->missions[idx] = (u8)((val << 3) | (old & ~0xf8));
    if (old != *(volatile u8 *)&o->missions[idx]) {
        Dirty_02013504();
    }
}

#pragma thumb on

void SaveData_SetMissionRank(SaveData *o, s32 idx, u32 val)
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
    if (val == 10 && (*(G_02013504_SaveData_SetMissionRank * *)&gGameData)->fb08 != 0x10 && !(u8)((o->challenges[1] >> 6) & 1)) {
        ((u8 *)&sNewChallenges)[1] |= 2;
        o->challenges[1] |= 0x40;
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
    if (all && (*(G_02013504_SaveData_SetMissionRank * *)&gGameData)->fb08 != 0x10 && !(u8)((o->challenges[2] >> 1) & 1)) {
        ((u8 *)&sNewChallenges)[2] |= 0x40;
        o->challenges[2] |= 2;
        Dirty_02013504();
        Check1_02013504(o);
    }
}

#pragma thumb reset

struct Sub_0201399c {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void Refresh();
};

struct G_0201399c_SaveData_SetCupRank {
    u8 pad0[8];
    Sub_0201399c *f8;
    u8 padc[0xb08 - 0xc];
    s32 fb08;
    u8 padb0c[0x1410 - 0xb0c];
    u8 f1410;
};

static inline void Dirty_0201399c(void)
{
    if (!(*(G_0201399c_SaveData_SetCupRank * *)&gGameData)->f1410) {
        (*(G_0201399c_SaveData_SetCupRank * *)&gGameData)->f8->Refresh();
    }
}

static inline BOOL IsSet_0201399c(SaveData *o, s32 i)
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

static inline s32 Count_0201399c(SaveData *o)
{
    s32 n = 0;
    s32 i;
    for (i = 0; i < 50; i++) {
        if (IsSet_0201399c(o, i)) {
            n++;
        }
    }
    return n;
}

static inline s32 CountB_0201399c(SaveData *o)
{
    s32 i;
    s32 n = 0;
    for (i = 0; i < 50; i++) {
        if (IsSet_0201399c(o, i)) {
            n++;
        }
    }
    return n;
}

static inline void Check3_0201399c(SaveData *o)
{
    if (CountB_0201399c(o) == 49 && (*(G_0201399c_SaveData_SetCupRank * *)&gGameData)->fb08 != 0x10 && !(u8)((o->challenges[5] >> 7) & 1)) {
        ((u8 *)&sNewChallenges)[5] |= 1;
        o->challenges[5] |= 0x80;
        Dirty_0201399c();
        SaveData_CheckAllChallenges(o);
    }
}

static inline void Check2_0201399c(SaveData *o)
{
    if (CountB_0201399c(o) == 49 && (*(G_0201399c_SaveData_SetCupRank * *)&gGameData)->fb08 != 0x10 && !(u8)((o->challenges[5] >> 7) & 1)) {
        ((u8 *)&sNewChallenges)[5] |= 1;
        o->challenges[5] |= 0x80;
        Dirty_0201399c();
        Check3_0201399c(o);
    }
}

static inline void Check1_0201399c(SaveData *o)
{
    if (Count_0201399c(o) == 49 && (*(G_0201399c_SaveData_SetCupRank * *)&gGameData)->fb08 != 0x10 && !(u8)((o->challenges[5] >> 7) & 1)) {
        ((u8 *)&sNewChallenges)[5] |= 1;
        o->challenges[5] |= 0x80;
        Dirty_0201399c();
        Check2_0201399c(o);
    }
}

static inline u32 Get_0201399c(SaveData *o, s32 i)
{
    if (i < 6) {
        return (u8)((o->cups[i] & 0xfc) >> 3);
    }
    return 0;
}

#pragma thumb on

void SaveData_SetCupRank(SaveData *o, s32 idx, u32 val)
{
    u8 n;
    u32 i;
    u8 old;

    if (idx >= 6 || val >= (u8)((o->cups[idx] & 0xfc) >> 3)) {
        return;
    }
    old = o->cups[idx];
    o->cups[idx] = (u8)((val << 3) | (old & ~0xfc));
    if (old != *(volatile u8 *)&o->cups[idx]) {
        Dirty_0201399c();
    }
    if (idx == 0 && val == 0 && (*(G_0201399c_SaveData_SetCupRank * *)&gGameData)->fb08 != 0x10 && !(u8)((o->challenges[0] >> 6) & 1)) {
        ((u8 *)&sNewChallenges)[0] |= 2;
        o->challenges[0] |= 0x40;
        Dirty_0201399c();
        Check1_0201399c(o);
    }
    n = 0;
    for (i = 0; i < 6; i++) {
        if ((u8)((o->cups[i] & 0xfc) >> 3) != 0) {
            break;
        }
        n++;
    }
    if (n == 6 && (*(G_0201399c_SaveData_SetCupRank * *)&gGameData)->fb08 != 0x10 && !(u8)(o->challenges[1] & 1)) {
        ((u8 *)&sNewChallenges)[1] |= 0x80;
        o->challenges[1] |= 1;
        Dirty_0201399c();
        Check1_0201399c(o);
    }
}

s32 SaveData_IsCupBonusAwarded(s32 p0, s32 p1) {
    if ((s32)p1 >= 6) {
        return 0;
    }
    if ((2 & *(u8 *)((u8 *)p0 + (s32)p1)) != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset

struct Sub_02013e14 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void Refresh();
};

struct G_02013e14_SaveData_SetCupBonusAwarded {
    u8 pad0[8];
    Sub_02013e14 *f8;
    u8 padc[0x1410 - 0xc];
    u8 f1410;
};

#pragma thumb on

void SaveData_SetCupBonusAwarded(u8 *o, s32 i, BOOL on)
{
    if (i < 6) {
        if (on) {
            o[i] |= 2;
        } else {
            o[i] &= ~2;
        }
        if ((*(G_02013e14_SaveData_SetCupBonusAwarded * *)&gGameData)->f1410 == 0) {
            (*(G_02013e14_SaveData_SetCupBonusAwarded * *)&gGameData)->f8->Refresh();
        }
    }
}

void SaveData_SetRacerOwned(s32 p0, s32 p1) {
    s32 v0;
    if ((s32)p1 < 0x14) {
        s32 t1 = *(u8 *)((u8 *)((u8 *)p0 + 0x44) + ((u32)(s32)p1 >> 3));
        *(u8 *)((u8 *)((u8 *)p0 + 0x44) + ((u32)(s32)p1 >> 3)) = (((u32)((1 << ((s32)p1 & 7)) << 0x18) >> 0x18) | *(u8 *)((u8 *)((u8 *)p0 + 0x44) + ((u32)(s32)p1 >> 3)));
        v0 = t1;
    }
    s32 t2 = *(u32 *)((u8 *)&gGameData);
    if (*(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0x1410) == 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t2 + 0x8) + 0x18))(*(u32 *)((u8 *)t2 + 0x8), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t2 + 0x8) + 0x18), v0);
    }
    SaveData_CheckShopChallenges((SaveData *)p0);
}

void SaveData_SetTrackOwned(s32 p0, s32 p1) {
    s32 v0;
    if ((s32)p1 < 0x18) {
        s32 t1 = *(u8 *)((u8 *)((u8 *)p0 + 0x47) + ((u32)(s32)p1 >> 3));
        *(u8 *)((u8 *)((u8 *)p0 + 0x47) + ((u32)(s32)p1 >> 3)) = (((u32)((1 << ((s32)p1 & 7)) << 0x18) >> 0x18) | *(u8 *)((u8 *)((u8 *)p0 + 0x47) + ((u32)(s32)p1 >> 3)));
        v0 = t1;
    }
    s32 t2 = *(u32 *)((u8 *)&gGameData);
    if (*(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0x1410) == 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t2 + 0x8) + 0x18))(*(u32 *)((u8 *)t2 + 0x8), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t2 + 0x8) + 0x18), v0);
    }
    SaveData_CheckShopChallenges((SaveData *)p0);
}

void SaveData_SetMusicOwned(s32 p0, s32 p1) {
    s32 v0;
    if ((s32)p1 < 0x18) {
        s32 t1 = *(u8 *)((u8 *)((u8 *)p0 + 0x4a) + ((u32)(s32)p1 >> 3));
        *(u8 *)((u8 *)((u8 *)p0 + 0x4a) + ((u32)(s32)p1 >> 3)) = (((u32)((1 << ((s32)p1 & 7)) << 0x18) >> 0x18) | *(u8 *)((u8 *)((u8 *)p0 + 0x4a) + ((u32)(s32)p1 >> 3)));
        v0 = t1;
    }
    s32 t2 = *(u32 *)((u8 *)&gGameData);
    if (*(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0x1410) == 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t2 + 0x8) + 0x18))(*(u32 *)((u8 *)t2 + 0x8), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t2 + 0x8) + 0x18), v0);
    }
    SaveData_CheckShopChallenges((SaveData *)p0);
}

#pragma thumb reset

struct Sub_02013f18 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void Refresh();
};

struct G_02013f18_SaveData_CheckShopChallenges {
    u8 pad0[8];
    Sub_02013f18 *f8;
    u8 padc[0xb08 - 0xc];
    s32 fb08;
    u8 padb0c[0x1410 - 0xb0c];
    u8 f1410;
};

static inline void Dirty_02013f18(void)
{
    if (!(*(G_02013f18_SaveData_CheckShopChallenges * *)&gGameData)->f1410) {
        (*(G_02013f18_SaveData_CheckShopChallenges * *)&gGameData)->f8->Refresh();
    }
}

static inline BOOL IsSet_02013f18(SaveData *o, s32 i)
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

static inline s32 Count_02013f18(SaveData *o)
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

static inline s32 CountB_02013f18(SaveData *o)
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

static inline void Check3_02013f18(SaveData *o)
{
    if (CountB_02013f18(o) == 49 && (*(G_02013f18_SaveData_CheckShopChallenges * *)&gGameData)->fb08 != 0x10 && !(u8)((o->challenges[5] >> 7) & 1)) {
        ((u8 *)&sNewChallenges)[5] |= 1;
        o->challenges[5] |= 0x80;
        Dirty_02013f18();
        SaveData_CheckAllChallenges(o);
    }
}

static inline void Check2_02013f18(SaveData *o)
{
    if (CountB_02013f18(o) == 49 && (*(G_02013f18_SaveData_CheckShopChallenges * *)&gGameData)->fb08 != 0x10 && !(u8)((o->challenges[5] >> 7) & 1)) {
        ((u8 *)&sNewChallenges)[5] |= 1;
        o->challenges[5] |= 0x80;
        Dirty_02013f18();
        Check3_02013f18(o);
    }
}

static inline void Check1_02013f18(SaveData *o)
{
    if (Count_02013f18(o) == 49 && (*(G_02013f18_SaveData_CheckShopChallenges * *)&gGameData)->fb08 != 0x10 && !(u8)((o->challenges[5] >> 7) & 1)) {
        ((u8 *)&sNewChallenges)[5] |= 1;
        o->challenges[5] |= 0x80;
        Dirty_02013f18();
        Check2_02013f18(o);
    }
}

#pragma thumb on

void SaveData_CheckShopChallenges(SaveData *o)
{
    s32 i;

    if ((*(G_02013f18_SaveData_CheckShopChallenges * *)&gGameData)->fb08 != 0x10 && !(u8)((o->challenges[2] >> 6) & 1)) {
        ((u8 *)&sNewChallenges)[2] |= 2;
        o->challenges[2] |= 0x40;
        Dirty_02013f18();
        Check1_02013f18(o);
    }
    for (i = 0; i < 20; i++) {
        if (!(u8)((o->ownedRacers[(u32)i >> 3] >> (i & 7)) & 1)) {
            return;
        }
    }
    for (i = 0; i < 24; i++) {
        if (!(u8)((o->ownedTracks[(u32)i >> 3] >> (i & 7)) & 1)) {
            return;
        }
    }
    for (i = 0; i < 24; i++) {
        if (!(u8)((o->ownedMusic[(u32)i >> 3] >> (i & 7)) & 1)) {
            return;
        }
    }
    if ((*(G_02013f18_SaveData_CheckShopChallenges * *)&gGameData)->fb08 != 0x10 && !(u8)((o->challenges[2] >> 7) & 1)) {
        ((u8 *)&sNewChallenges)[2] |= 1;
        o->challenges[2] |= 0x80;
        Dirty_02013f18();
        Check1_02013f18(o);
    }
}

s32 SaveData_GetPercentUnlocked(u8 *o)
{
    s32 n = 0;
    s32 i;
    for (i = 0; i < 0x14; i++) {
        if ((u8)((o[0x44 + ((u32)i >> 3)] >> (i & 7)) & 1)) {
            n++;
        }
    }
    for (i = 0; i < 0x18; i++) {
        if ((u8)((o[0x47 + ((u32)i >> 3)] >> (i & 7)) & 1)) {
            n++;
        }
    }
    for (i = 0; i < 0x18; i++) {
        if ((u8)((o[0x4a + ((u32)i >> 3)] >> (i & 7)) & 1)) {
            n++;
        }
    }
    return (n - 0x18) * 100 / 0x2c;
}

void SaveData_SetMissionUnlocked(s32 p0, s32 p1) {
    s32 v0;
    s32 v1;
    if ((s32)p1 < 0x37) {
        s32 t2 = *(u8 *)((u8 *)((u8 *)p0 + 0x6) + (s32)p1);
        *(u8 *)((u8 *)((u8 *)p0 + 0x6) + (s32)p1) = (1 | *(u8 *)((u8 *)((u8 *)p0 + 0x6) + (s32)p1));
        v0 = t2;
        v1 = (s32)((u8 *)p0 + 0x6);
    }
    s32 t3 = *(u32 *)((u8 *)&gGameData);
    if (*(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0x1410) == 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t3 + 0x8) + 0x18))(*(u32 *)((u8 *)t3 + 0x8), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t3 + 0x8) + 0x18), v0, v1);
    }
}

void SaveData_SetCupUnlocked(s32 p0, s32 p1) {
    s32 v0;
    s32 v1;
    if ((s32)p1 < 6) {
        s32 t2 = (1 | *(u8 *)((u8 *)p0 + (s32)p1));
        s32 t3 = *(u8 *)((u8 *)p0 + (s32)p1);
        *(u8 *)((u8 *)p0 + (s32)p1) = t2;
        v0 = t2;
        v1 = t3;
    }
    s32 t4 = *(u32 *)((u8 *)&gGameData);
    if (*(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0x1410) == 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t4 + 0x8) + 0x18))(*(u32 *)((u8 *)t4 + 0x8), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t4 + 0x8) + 0x18), v0, v1);
    }
}

#pragma thumb reset

struct Sub_02014464 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void Refresh();
};

struct G_02014464_SaveData_SetMissionPassed {
    u8 pad0[8];
    Sub_02014464 *f8;
    u8 padc[0xb08 - 0xc];
    s32 fb08;
    u8 padb0c[0x1410 - 0xb0c];
    u8 f1410;
};

static inline void Dirty_02014464(void)
{
    if (!(*(G_02014464_SaveData_SetMissionPassed * *)&gGameData)->f1410) {
        (*(G_02014464_SaveData_SetMissionPassed * *)&gGameData)->f8->Refresh();
    }
}

static inline BOOL IsSet_02014464(SaveData *o, s32 i)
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

static inline s32 Count_02014464(SaveData *o)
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

static inline s32 CountB_02014464(SaveData *o)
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

static inline void Check3_02014464(SaveData *o)
{
    if (CountB_02014464(o) == 49 && (*(G_02014464_SaveData_SetMissionPassed * *)&gGameData)->fb08 != 0x10 && !(u8)((o->challenges[5] >> 7) & 1)) {
        ((u8 *)&sNewChallenges)[5] |= 1;
        o->challenges[5] |= 0x80;
        Dirty_02014464();
        SaveData_CheckAllChallenges(o);
    }
}

static inline void Check2_02014464(SaveData *o)
{
    if (CountB_02014464(o) == 49 && (*(G_02014464_SaveData_SetMissionPassed * *)&gGameData)->fb08 != 0x10 && !(u8)((o->challenges[5] >> 7) & 1)) {
        ((u8 *)&sNewChallenges)[5] |= 1;
        o->challenges[5] |= 0x80;
        Dirty_02014464();
        Check3_02014464(o);
    }
}

static inline void Check1_02014464(SaveData *o)
{
    if (Count_02014464(o) == 49 && (*(G_02014464_SaveData_SetMissionPassed * *)&gGameData)->fb08 != 0x10 && !(u8)((o->challenges[5] >> 7) & 1)) {
        ((u8 *)&sNewChallenges)[5] |= 1;
        o->challenges[5] |= 0x80;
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

static inline BOOL Flag_02014464(SaveData *o, s32 i)
{
    if (i < 0x37) {
        return (o->missions[i] & 2) ? TRUE : FALSE;
    }
    return FALSE;
}

#pragma thumb on

void SaveData_SetMissionPassed(SaveData *o, s32 idx)
{
    BOOL allA;
    BOOL allB;
    s32 i;

    if (idx >= 0x37) {
        return;
    }
    o->missions[idx] |= 2;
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
    if (allA && (*(G_02014464_SaveData_SetMissionPassed * *)&gGameData)->fb08 != 0x10 && !(u8)(o->challenges[2] & 1)) {
        ((u8 *)&sNewChallenges)[2] |= 0x80;
        o->challenges[2] |= 1;
        Dirty_02014464();
        Check1_02014464(o);
    }
    if (allB && (*(G_02014464_SaveData_SetMissionPassed * *)&gGameData)->fb08 != 0x10 && !(u8)((o->challenges[1] >> 7) & 1)) {
        ((u8 *)&sNewChallenges)[1] |= 1;
        o->challenges[1] |= 0x80;
        Dirty_02014464();
        Check1_02014464(o);
    }
}

#pragma thumb reset

struct Sub_020148f0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void Refresh();
};

struct G_020148f0_SaveData_SetTimeTrialCompleted {
    u8 pad0[8];
    Sub_020148f0 *f8;
    u8 padc[0xb08 - 0xc];
    s32 fb08;
    u8 padb0c[0x1410 - 0xb0c];
    u8 f1410;
};

static inline void Dirty_020148f0(void)
{
    if (!(*(G_020148f0_SaveData_SetTimeTrialCompleted * *)&gGameData)->f1410) {
        (*(G_020148f0_SaveData_SetTimeTrialCompleted * *)&gGameData)->f8->Refresh();
    }
}

static inline BOOL IsSet_020148f0(SaveData *o, s32 i)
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

static inline s32 Count_020148f0(SaveData *o)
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

static inline s32 CountB_020148f0(SaveData *o)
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

static inline void Check3_020148f0(SaveData *o)
{
    if (Count_020148f0(o) == 49 && (*(G_020148f0_SaveData_SetTimeTrialCompleted * *)&gGameData)->fb08 != 0x10 && !(u8)((o->challenges[5] >> 7) & 1)) {
        ((u8 *)&sNewChallenges)[5] |= 1;
        o->challenges[5] |= 0x80;
        Dirty_020148f0();
        SaveData_CheckAllChallenges(o);
    }
}

static inline void Check2_020148f0(SaveData *o)
{
    if (Count_020148f0(o) == 49 && (*(G_020148f0_SaveData_SetTimeTrialCompleted * *)&gGameData)->fb08 != 0x10 && !(u8)((o->challenges[5] >> 7) & 1)) {
        ((u8 *)&sNewChallenges)[5] |= 1;
        o->challenges[5] |= 0x80;
        Dirty_020148f0();
        Check3_020148f0(o);
    }
}

static inline void Check1_020148f0(SaveData *o)
{
    if (CountB_020148f0(o) == 49 && (*(G_020148f0_SaveData_SetTimeTrialCompleted * *)&gGameData)->fb08 != 0x10 && !(u8)((o->challenges[5] >> 7) & 1)) {
        ((u8 *)&sNewChallenges)[5] |= 1;
        o->challenges[5] |= 0x80;
        Dirty_020148f0();
        Check2_020148f0(o);
    }
}

static inline BOOL Any_020148f0(SaveData *o)
{
    u8 i;
    for (i = 0; i < 24; i++) {
        if ((u8)((o->timeTrialsCompleted[(u32)i >> 3] >> (i & 7)) & 1)) {
            return TRUE;
        }
    }
    return FALSE;
}

static inline BOOL All_020148f0(SaveData *o)
{
    u8 i;
    for (i = 0; i < 24; i++) {
        if (!(u8)((o->timeTrialsCompleted[(u32)i >> 3] >> (i & 7)) & 1)) {
            return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb on

BOOL SaveData_SetTimeTrialCompleted(SaveData *o, u32 idx)
{
    if (idx >= 24) {
        return FALSE;
    }
    o->timeTrialsCompleted[idx >> 3] |= (u8)(1 << (idx & 7));
    Dirty_020148f0();
    if (Any_020148f0(o) && (*(G_020148f0_SaveData_SetTimeTrialCompleted * *)&gGameData)->fb08 != 0x10 && !(u8)((o->challenges[1] >> 2) & 1)) {
        ((u8 *)&sNewChallenges)[1] |= 0x20;
        o->challenges[1] |= 4;
        Dirty_020148f0();
        Check1_020148f0(o);
    }
    if (All_020148f0(o) && (*(G_020148f0_SaveData_SetTimeTrialCompleted * *)&gGameData)->fb08 != 0x10 && !(u8)((o->challenges[1] >> 3) & 1)) {
        ((u8 *)&sNewChallenges)[1] |= 0x10;
        o->challenges[1] |= 8;
        Dirty_020148f0();
        Check1_020148f0(o);
    }
    return TRUE;
}

BOOL SaveData_IsTimeTrialCompleted(u8 *o, s32 i)
{
    if ((u8)((o[0x53 + ((u32)i >> 3)] >> (i & 7)) & 1)) {
        return TRUE;
    }
    return FALSE;
}

void SaveData_SetStaffTimeBeaten(s32 p0, s32 p1) {
    s32 t0 = *(u8 *)((u8 *)((u8 *)p0 + 0x56) + ((u32)(s32)p1 >> 3));
    *(u8 *)((u8 *)((u8 *)p0 + 0x56) + ((u32)(s32)p1 >> 3)) = (((u32)((1 << ((s32)p1 & 7)) << 0x18) >> 0x18) | *(u8 *)((u8 *)((u8 *)p0 + 0x56) + ((u32)(s32)p1 >> 3)));
    s32 t1 = *(u32 *)((u8 *)&gGameData);
    if (*(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0x1410) == 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t1 + 0x8) + 0x18))(*(u32 *)((u8 *)t1 + 0x8), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t1 + 0x8) + 0x18), t0, ((u32)(s32)p1 >> 3));
    }
}

BOOL SaveData_IsStaffTimeBeaten(u8 *o, s32 i)
{
    if ((u8)((o[0x56 + ((u32)i >> 3)] >> (i & 7)) & 1)) {
        return TRUE;
    }
    return FALSE;
}

s32 SaveData_AreAllStaffTimesBeaten(s32 p0) {
    if (*(u8 *)((u8 *)p0 + 0x56) == 0xff) {
        if (*(u8 *)((u8 *)p0 + 0x57) == 0xff) {
            if (*(u8 *)((u8 *)p0 + 0x58) == 0xff) {
                return 1;
            }
        }
    }
    return 0;
}

#pragma thumb reset

static inline BOOL IsSet(u8 *o, s32 i)
{
    if (i < 50) {
        if ((u8)((o[0x3d + ((u32)i >> 3)] >> (i & 7)) & 1)) {
            return TRUE;
        } else {
            return FALSE;
        }
    }
    return FALSE;
}

#pragma thumb on

s32 SaveData_CountChallenges(u8 *o)
{
    s32 n = 0;
    s32 i;
    for (i = 0; i < 50; i++) {
        if (IsSet(o, i)) {
            n++;
        }
    }
    return n;
}

#pragma thumb reset

struct Sub_02014e64 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void Refresh();
};

struct G_02014e64_SaveData_CheckAllChallenges {
    u8 pad0[8];
    Sub_02014e64 *f8;
    u8 padc[0xb08 - 0xc];
    s32 fb08;
    u8 padb0c[0x1410 - 0xb0c];
    u8 f1410;
};

static inline BOOL IsSet_02014e64(SaveData *o, s32 i)
{
    if (i < 50) {
        if ((u8)((((u8 *)&o->challenges)[(u32)i >> 3] >> (i & 7)) & 1)) {
            return TRUE;
        } else {
            return FALSE;
        }
    }
    return FALSE;
}

#pragma thumb on

void SaveData_CheckAllChallenges(SaveData *o)
{
    s32 i;
    s32 n = 0;

    for (i = 0; i < 50; i++) {
        if (IsSet_02014e64(o, i)) {
            n++;
        }
    }
    if (n == 49 && (*(G_02014e64_SaveData_CheckAllChallenges * *)&gGameData)->fb08 != 0x10 && !(u8)((o->challenges[5] >> 7) & 1)) {
        sNewChallenges.f5 |= 1;
        o->challenges[5] |= 0x80;
        if (!(*(G_02014e64_SaveData_CheckAllChallenges * *)&gGameData)->f1410) {
            (*(G_02014e64_SaveData_CheckAllChallenges * *)&gGameData)->f8->Refresh();
        }
        if (SaveData_CountChallenges((u8 *)o) == 49 && (*(G_02014e64_SaveData_CheckAllChallenges * *)&gGameData)->fb08 != 0x10 && !SaveData_IsChallengeUnlocked((u8 *)o, 47)) {
            SaveData_SetChallengeNew(47, 1);
            SaveData_SetBit((s32)o, 47, (s32)((u8 *)&o->challenges));
            if (!(*(G_02014e64_SaveData_CheckAllChallenges * *)&gGameData)->f1410) {
                (*(G_02014e64_SaveData_CheckAllChallenges * *)&gGameData)->f8->Refresh();
            }
            if (SaveData_CountChallenges((u8 *)o) == 49) {
                SaveData_UnlockChallenge(o, 47);
            }
        }
    }
}

void SaveData_SetRacerPlayed(s32 p0, s32 p1) {
    s32 v0;
    s32 v1;
    if ((s32)p1 < 0x14) {
        s32 t2 = *(u8 *)((u8 *)((u8 *)p0 + 0x4d) + ((u32)(s32)p1 >> 3));
        *(u8 *)((u8 *)((u8 *)p0 + 0x4d) + ((u32)(s32)p1 >> 3)) = (((u32)((1 << ((s32)p1 & 7)) << 0x18) >> 0x18) | *(u8 *)((u8 *)((u8 *)p0 + 0x4d) + ((u32)(s32)p1 >> 3)));
        v0 = t2;
        v1 = ((u32)(s32)p1 >> 3);
    }
    s32 t3 = *(u32 *)((u8 *)&gGameData);
    if (*(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0x1410) == 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t3 + 0x8) + 0x18))(*(u32 *)((u8 *)t3 + 0x8), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t3 + 0x8) + 0x18), v0, v1);
    }
}

void SaveData_SetTrackPlayed(s32 p0, s32 p1) {
    s32 v0;
    s32 v1;
    if ((s32)p1 < 0x18) {
        s32 t2 = *(u8 *)((u8 *)((u8 *)p0 + 0x50) + ((u32)(s32)p1 >> 3));
        *(u8 *)((u8 *)((u8 *)p0 + 0x50) + ((u32)(s32)p1 >> 3)) = (((u32)((1 << ((s32)p1 & 7)) << 0x18) >> 0x18) | *(u8 *)((u8 *)((u8 *)p0 + 0x50) + ((u32)(s32)p1 >> 3)));
        v0 = t2;
        v1 = ((u32)(s32)p1 >> 3);
    }
    s32 t3 = *(u32 *)((u8 *)&gGameData);
    if (*(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0x1410) == 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t3 + 0x8) + 0x18))(*(u32 *)((u8 *)t3 + 0x8), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t3 + 0x8) + 0x18), v0, v1);
    }
}

void SaveData_SetMissionPlayed(s32 p0, s32 p1) {
    s32 v0;
    s32 v1;
    if ((s32)p1 < 0x37) {
        s32 t2 = *(u8 *)((u8 *)((u8 *)p0 + 0x6) + (s32)p1);
        *(u8 *)((u8 *)((u8 *)p0 + 0x6) + (s32)p1) = (4 | *(u8 *)((u8 *)((u8 *)p0 + 0x6) + (s32)p1));
        v0 = t2;
        v1 = (s32)((u8 *)p0 + 0x6);
    }
    s32 t3 = *(u32 *)((u8 *)&gGameData);
    if (*(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0x1410) == 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t3 + 0x8) + 0x18))(*(u32 *)((u8 *)t3 + 0x8), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t3 + 0x8) + 0x18), v0, v1);
    }
}

BOOL SaveData_IsRacerPlayed(u8 *o, s32 i)
{
    if (i < 0x14) {
        if ((u8)((o[0x4d + ((u32)i >> 3)] >> (i & 7)) & 1)) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

BOOL SaveData_IsTrackPlayed(u8 *o, s32 i)
{
    if (i < 0x18) {
        if ((u8)((o[0x50 + ((u32)i >> 3)] >> (i & 7)) & 1)) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

u8 SaveData_GetBit(void *o, s32 i, u8 *bits)
{
    return (u8)((bits[(u32)i >> 3] >> (i & 7)) & 1);
}

void SaveData_SetBit(s32 p0, s32 p1, s32 p2) {
    u8 t0 = *(u8 *)((u8 *)p2 + ((u32)(s32)p1 >> 3));
    *(u8 *)((u8 *)p2 + ((u32)(s32)p1 >> 3)) = (t0 | ((u32)((1 << ((s32)p1 & 7)) << 0x18) >> 0x18));
}

void SaveData_ClearBit(s32 p0, s32 p1, s32 p2) {
    u8 t0 = *(u8 *)((u8 *)p2 + ((u32)(s32)p1 >> 3));
    *(u8 *)((u8 *)p2 + ((u32)(s32)p1 >> 3)) = (t0 & ((u32)(~(1 << ((s32)p1 & 7)) << 0x18) >> 0x18));
}

void SaveData_IncrementU8(s32 p0, u8 *p1) {
    s32 t0 = *(u8 *)p1;
    if (t0 != 0xff) {
        *(u8 *)p1 = (t0 + 0x1);
        s32 t1 = *(u32 *)((u8 *)&gGameData);
        if (*(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0x1410) == 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t1 + 0x8) + 0x18))(*(u32 *)((u8 *)t1 + 0x8), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t1 + 0x8) + 0x18));
        }
    }
}

void SaveData_IncrementU16(s32 p0, u8 *p1) {
    s32 t0 = *(u16 *)p1;
    if (t0 != 0xffff) {
        *(u16 *)p1 = (t0 + 0x1);
        s32 t1 = *(u32 *)((u8 *)&gGameData);
        if (*(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0x1410) == 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t1 + 0x8) + 0x18))(*(u32 *)((u8 *)t1 + 0x8), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t1 + 0x8) + 0x18), t0);
        }
    }
}

void SaveData_IncrementU32(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)p1;
    if (t0 != -1) {
        *(u32 *)p1 = (t0 + 0x1);
        s32 t1 = *(u32 *)((u8 *)&gGameData);
        if (*(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0x1410) == 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t1 + 0x8) + 0x18))(*(u32 *)((u8 *)t1 + 0x8), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t1 + 0x8) + 0x18), t0);
        }
    }
}

void SaveData_SetMaxU8(s32 p0, u8 *p1, s32 p2) {
    if ((u32)(s32)p2 >= (u32)*(u8 *)p1) {
        *(u8 *)p1 = p2;
        s32 t0 = *(u32 *)((u8 *)&gGameData);
        if (*(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0x1410) == 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t0 + 0x8) + 0x18))(*(u32 *)((u8 *)t0 + 0x8), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t0 + 0x8) + 0x18));
        }
    }
}

void SaveData_SetMaxU16(s32 p0, u8 *p1, s32 p2) {
    if ((u32)(s32)p2 >= (u32)*(u16 *)p1) {
        *(u16 *)p1 = p2;
        s32 t0 = *(u32 *)((u8 *)&gGameData);
        if (*(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0x1410) == 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t0 + 0x8) + 0x18))(*(u32 *)((u8 *)t0 + 0x8), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t0 + 0x8) + 0x18));
        }
    }
}

#pragma thumb reset

static inline int Lookup(u32 id)
{
    u8 i;
    for (i = 0; i < 0x18; i++) {
        if (id == kStaffLapTimes[i].track) {
            return data_020ec316[id].val;
        }
    }
    return 0;
}

#pragma thumb on

u16 TrackTimes_GetBestLap(TrackRecord *o, u32 id)
{
    if (id < 0x18) {
        if (o[id].license) {
            return o[id].frames;
        }
        return Lookup(id);
    }
    return 0;
}

#pragma thumb reset

static inline int Lookup_TrackTimes_GetBestLapCharacter(u32 id)
{
    u8 i;
    for (i = 0; i < 0x18; i++) {
        if (id == kStaffLapTimes[i].track) {
            return data_020ec315[id].cnt;
        }
    }
    return 0;
}

#pragma thumb on

u8 TrackTimes_GetBestLapCharacter(TrackRecord *o, u32 id)
{
    if (id < 0x18) {
        if (o[id].license) {
            return o[id].character;
        }
        return Lookup_TrackTimes_GetBestLapCharacter(id);
    }
    return 0;
}

s32 TrackTimes_GetBestLapLicense(s32 p0, s32 p1) {
    if ((u32)(s32)p1 < (u32)0x18) {
        return *(u8 *)((u8 *)((s32)p0 + ((s32)p1 << 2)) + 0x2);
    }
    return 0;
}

void TrackTimes_SetBestLap(s32 p0, s32 p1, s32 p2) {
    if ((u32)(s32)p1 < (u32)0x18) {
        *(u16 *)((u8 *)p0 + ((s32)p1 << 2)) = p2;
    }
}

void TrackTimes_SetBestLapCharacter(s32 p0, s32 p1, s32 p2) {
    if ((u32)(s32)p1 < (u32)0x18) {
        *(u8 *)((u8 *)((s32)p0 + ((s32)p1 << 2)) + 0x3) = p2;
    }
}

void TrackTimes_SetBestLapLicense(s32 p0, s32 p1, s32 p2) {
    if ((u32)(s32)p1 < (u32)0x18) {
        *(u8 *)((u8 *)((s32)p0 + ((s32)p1 << 2)) + 0x2) = p2;
    }
}

void TrackTimes_ClearBestLap(s32 p0, s32 p1) {
    if ((u32)(s32)p1 < (u32)0x18) {
        *(u16 *)((u8 *)p0 + ((s32)p1 << 2)) = 0;
        *(u8 *)((u8 *)((s32)p0 + ((s32)p1 << 2)) + 0x2) = 0;
        *(u8 *)((u8 *)((s32)p0 + ((s32)p1 << 2)) + 0x3) = 0;
    }
}

#pragma thumb reset

static inline u16 Lookup_TrackTimes_GetBestTotal(u32 id)
{
    u8 i;
    for (i = 0; i < 0x18; i++) {
        if (id == kStaffLapTimes[i].track) {
            return data_020ec316[id].val;
        }
    }
    return 0;
}

static inline int Scaled(u32 id)
{
    if (id < 0x18) {
        return (Lookup_TrackTimes_GetBestTotal(id) * 300) / 100;
    }
    return 0;
}

#pragma thumb on

int TrackTimes_GetBestTotal(TrackTimes *o, u32 id)
{
    if (id < 0x18) {
        if (o->bestTotal[id].license) {
            return o->bestTotal[id].frames;
        }
        return Scaled(id);
    }
    return 0;
}

#pragma thumb reset

static inline u16 lookup(u32 id) {
    u8 i;
    for (i = 0; i < 0x18; i++) {
        if (id == kStaffLapTimes[i].track) {
            return kStaffLapTimes[id].frames;
        }
    }
    return 0;
}

#pragma thumb on
int TrackTimes_GetStaffTotal(int unused, u32 id) {
    if (id < 0x18) {
        return (lookup(id) * 300) / 100;
    }
    return 0;
}

void TrackTimes_SetBestTotal(s32 p0, s32 p1, s32 p2) {
    if ((u32)(s32)p1 < (u32)0x18) {
        *(u16 *)(((s32)p0 + ((s32)p1 << 2)) + 0x60) = p2;
    }
}

void TrackTimes_SetBestTotalCharacter(s32 p0, s32 p1, s32 p2) {
    if ((u32)(s32)p1 < (u32)0x18) {
        *(u8 *)(((s32)p0 + ((s32)p1 << 2)) + 0x63) = p2;
    }
}

void TrackTimes_SetBestTotalLicense(s32 p0, s32 p1, s32 p2) {
    if ((u32)(s32)p1 < (u32)0x18) {
        *(u8 *)(((s32)p0 + ((s32)p1 << 2)) + 0x62) = p2;
    }
}

#pragma thumb reset

#define REG_DIVCNT   (*(vu16 *)0x04000280)
#define REG_DIV_NUMER (*(vu64_FriendRoster_FormatFriendKey *)0x04000290)
#define REG_DIV_NUMER_L (*(vu32 *)0x04000290)
#define REG_DIV_DENOM (*(vu64_FriendRoster_FormatFriendKey *)0x04000298)
#define REG_DIV_RESULT (*(u64 *)0x040002a0)
#define REG_DIV_RESULT_L (*(u32 *)0x040002a0)
#define REG_DIVREM_RESULT_L (*(vu32 *)0x040002a8)

static inline void div32(u32 n, u32 d) {
    REG_DIVCNT = 0;
    REG_DIV_NUMER_L = n;
    REG_DIV_DENOM = d;
}
static inline void div64(u64 n, u32 d) {
    REG_DIVCNT = 1;
    REG_DIV_NUMER = n;
    REG_DIV_DENOM = d;
}
static inline void waitDiv(void) {
    while (REG_DIVCNT & 0x8000) {}
}
static inline s32 getRes32(void) {
    s32 r;
    waitDiv();
    r = (s32)REG_DIV_RESULT_L;
    waitDiv();
    return r;
}
static inline s64 getRes64(void) {
    s64 r;
    waitDiv();
    r = (s64)REG_DIV_RESULT;
    waitDiv();
    return r;
}
static inline s32 getRem32(void) {
    return (s32)REG_DIVREM_RESULT_L;
}

#pragma thumb on
void FriendRoster_FormatFriendKey(u64 value, char *buf) {
    int pos = 0xf;
    int i;
    s32 q32;
    s64 q64;
    buf[--pos] = 0;
    for (i = 0; i < 12; i++) {
        if (value < 0x80000000ULL) {
            div32((u32)value, 10);
            q32 = getRes32();
            value = q32;
        } else {
            div64(value, 10);
            q64 = getRes64();
            value = q64;
        }
        buf[--pos] = getRem32() + '0';
        if (pos == 5 || pos == 10) {
            buf[--pos] = '-';
        }
    }
}

BOOL FriendRoster_ResetUserData(FriendRoster *p) {
    u32 i;
    DWC_CreateUserData((s32)p);
    p->ownFriendKey = DWC_CreateFriendKey((u8 *)p);
    for (i = 0; i < 0x40; i++) {
        if (((BOOL (*)(DWCFriendData *))DWC_IsValidFriendData)(&p->friends[i]) && DWCi_Acc_IsMutualBuddy((s32)&p->friends[i])) {
            DWCi_Acc_ClearBuddyFlags((s32)&p->friends[i]);
        }
    }
    ((void (*)(FriendRoster *))DWC_ClearDirtyFlag)(p);
    return TRUE;
}

void FriendRoster_UpdateFriendKey(FriendRoster *p) {
    DWCFriendData t;
    char buf[16];
    u32 i;
    char *q;
    p->ownFriendKey = DWC_CreateFriendKey((u8 *)p);
    DWC_CreateExchangeToken(p, &t);
    NetSession_SetLocalFriendData(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), (s32)&t);
    q = buf;
    i = 16;
    do {
        *q++ = 0;
    } while (--i);
    FriendRoster_FormatFriendKey(p->ownFriendKey, buf);
}
#pragma thumb reset

struct Sub_02015484 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void Refresh();
};

struct G_02015484_FriendRoster_SetFriendName {
    u8 pad0[8];
    Sub_02015484 *f8;
    u8 padc[0x1410 - 0xc];
    u8 f1410;
    u8 f1411;
    u8 f1412;
};

static inline BOOL StrDiff_02015484(const u8 *a, const u8 *b)
{
    do {
        if (*a++ != *b++) {
            return TRUE;
        }
    } while (*a != 0);
    return (*a != *b) ? TRUE : FALSE;
}

static inline void Dirty_02015484(void)
{
    if (!(*(G_02015484_FriendRoster_SetFriendName * *)&gGameData)->f1410) {
        (*(G_02015484_FriendRoster_SetFriendName * *)&gGameData)->f8->Refresh();
    }
    if (!(*(G_02015484_FriendRoster_SetFriendName * *)&gGameData)->f1410) {
        (*(G_02015484_FriendRoster_SetFriendName * *)&gGameData)->f1412 = 1;
    }
}
#pragma thumb on

bool FriendRoster_SetFriendName(Save_02015484 *o, s32 slot, const u16 *name, BOOL force)
{
    bool ret = false;

    if (name != 0) {
        u8 buf[12] = {0};
        for (u8 i = 0; i < 11; i++) {
            buf[i] = name[i];
        }
        if (o->ents[slot].name[0] == 0 || force || StrDiff_02015484(buf, o->ents[slot].name)) {
            ret = true;
            for (u8 i = 0; i < 10; i++) {
                if ((o->ents[slot].name[i] = buf[i]) == 0) {
                    break;
                }
            }
            Dirty_02015484();
        }
    } else if (force) {
        o->ents[slot].name[0] = 0;
        Dirty_02015484();
    }
    o->ents[slot].fa = 0;
    return ret;
}

#pragma thumb reset

struct Sub_02015598 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void Refresh();
};

struct G_02015598_FriendRoster_AddFriend {
    u8 pad0[8];
    Sub_02015598 *f8;
    u8 padc[0x1410 - 0xc];
    u8 f1410;
    u8 f1411;
    u8 f1412;
};

#pragma thumb on

static inline void Dirty_02015598(void)
{
    if (!(*(G_02015598_FriendRoster_AddFriend * *)&gGameData)->f1410) {
        (*(G_02015598_FriendRoster_AddFriend * *)&gGameData)->f8->Refresh();
    }
    if (!(*(G_02015598_FriendRoster_AddFriend * *)&gGameData)->f1410) {
        (*(G_02015598_FriendRoster_AddFriend * *)&gGameData)->f1412 = 1;
    }
}

s32 FriendRoster_AddFriend(FriendRoster *o, const DWCFriendData *key, s32 mode, s32 arg)
{
    DWCFriendData tmp;
    u64 id;
    u32 best;
    u32 i;

    DWC_CreateExchangeToken(o, &tmp);
    if (((BOOL (*)(const DWCFriendData *, const DWCFriendData *))DWC_IsEqualFriendData)(&tmp, key)) {
        return 1;
    }
    ((void (*)(DWCFriendData *, u64))DWC_CreateFriendKeyToken)(&tmp, o->ownFriendKey);
    if (((BOOL (*)(const DWCFriendData *, const DWCFriendData *))DWC_IsEqualFriendData)(&tmp, key)) {
        return 1;
    }
    id = DWC_GetFriendKey((void *)key);
    best = 64;
    for (i = 0; i < 64; i++) {
        if (((BOOL (*)(const DWCFriendData *))DWC_IsValidFriendData)(&o->friends[i])) {
            if ((id != 0 && o->records[i].friendKey == id) || ((BOOL (*)(const DWCFriendData *, const DWCFriendData *))DWC_IsEqualFriendData)(&o->friends[i], key)) {
                if (mode == 1 && o->records[i].unk_13 != 1) {
                    o->records[i].unk_13 = 1;
                    Dirty_02015598();
                }
                FriendRoster_SetFriendName((Save_02015484 *)o, i, (const u16 *)arg, 0);
                if (o->records[i].friendKey == 0) {
                    o->records[i].friendKey = DWC_GetFriendKey((void *)key);
                    if (o->records[i].friendKey != 0) {
                        Dirty_02015598();
                    }
                }
                return 0;
            }
        } else if (i < best) {
            best = i;
        }
    }
    if (best < 64) {
    MI_CpuCopy8(key, &o->friends[best], sizeof(DWCFriendData));
    MI_CpuFill8(&o->records[best], 0, sizeof(FriendRecord));
    o->records[best].unk_13 = mode;
    FriendRoster_SetFriendName((Save_02015484 *)o, best, (const u16 *)arg, 1);
    o->records[best].friendKey = DWC_GetFriendKey((void *)key);
    Dirty_02015598();
    return 5;
    }
    return 2;
}

BOOL FriendRoster_IsFull(FriendRoster *p) {
    u32 i;
    for (i = 0; i < 0x40; i++) {
        if (!((BOOL (*)(DWCFriendData *))DWC_IsValidFriendData)(&p->friends[i])) return FALSE;
    }
    return TRUE;
}

int FriendRoster_GetCount(FriendRoster *p) {
    int n = 0;
    u32 i;
    for (i = 0; i < 0x40; i++) {
        if (((BOOL (*)(DWCFriendData *))DWC_IsValidFriendData)(&p->friends[i])) n++;
    }
    return n;
}

s32 FriendRoster_DeleteFriend(s32 p0, s32 p1) {
    if ((u32)(s32)p1 < (u32)0x40) {
        s32 t0 = ((s32 (*)(...))DWC_IsValidFriendData)(((s32)((u8 *)p0 + 0x40) + (0xc * (s32)p1)));
        if (t0 != 0) {
            DWC_DeleteBuddyFriendData((void *)((s32)((u8 *)p0 + 0x40) + (0xc * (s32)p1)));
            MI_CpuFill8((void *)((s32)((u8 *)p0 + 0x360) + (0x14 * (s32)p1)), 0, 0x14);
            s32 t1 = *(u32 *)((u8 *)&gGameData);
            if (*(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0x1410) == 0) {
                ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t1 + 0x8) + 0x18))(*(u32 *)((u8 *)t1 + 0x8), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t1 + 0x8) + 0x18));
            }
            s32 t2 = *(u32 *)((u8 *)&gGameData);
            if (*(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0x1410) == 0) {
                *(u8 *)((u8 *)t2 + 0x1412) = 1;
            }
            return 1;
        }
        return 0;
    }
    return 0;
}

s32 FriendRoster_IsFriendConfirmed(s32 p0, s32 p1) {
    if ((u32)(s32)p1 < (u32)0x40) {
        s32 t0 = ((s32 (*)(...))DWC_IsValidFriendData)(((s32)((u8 *)p0 + 0x40) + (0xc * (s32)p1)));
        if (t0 != 0) {
            s32 t1 = ((s32 (*)(...))DWC_GetFriendDataType)(((s32)((u8 *)p0 + 0x40) + (0xc * (s32)p1)));
            if (t1 == 3) {
                s32 t2 = DWCi_Acc_IsMutualBuddy(((s32)((u8 *)p0 + 0x40) + (0xc * (s32)p1)));
                if (t2 != 0) {
                    s32 t3 = ((s32 (*)(...))DWCi_Acc_IsLostBuddy)(((s32)((u8 *)p0 + 0x40) + (0xc * (s32)p1)));
                    if (t3 == 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 License_GetRacePoints(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x14);
}

#pragma thumb reset

#define CUR(g) ((UnkStruct_020158a8_e *)((g) + (g)[0x1484] * 0x18))

#pragma thumb on
void License_AddRacePoints(License *p, u32 add) {
    p->racePoints += add;
    if (p->racePoints >= 99999999) p->racePoints = 99999999;
    if (p->racePoints >= kLicenseRankMiles[1]) CUR((*(u8 * *)&gGameData))->rank = 1;
    if (p->racePoints >= kLicenseRankMiles[2]) CUR((*(u8 * *)&gGameData))->rank = 2;
    if (p->racePoints >= kLicenseRankMiles[3]) CUR((*(u8 * *)&gGameData))->rank = 3;
    if (p->racePoints >= kLicenseRankMiles[4]) CUR((*(u8 * *)&gGameData))->rank = 4;
    if (p->racePoints >= kLicenseRankMiles[5]) CUR((*(u8 * *)&gGameData))->rank = 5;
    if (p->racePoints >= kLicenseRankMiles[6]) CUR((*(u8 * *)&gGameData))->rank = 6;
}

s32 License_GetSegaMiles(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x10);
}

void License_SetSegaMiles(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x10) = p1;
}

void License_AddSegaMiles(u8 *p0, s32 p1) {
    s32 t0 = (*(u32 *)((u8 *)p0 + 0x10) + (s32)p1);
    *(u32 *)((u8 *)p0 + 0x10) = t0;
    if ((u32)t0 >= (u32)0x5f5e0ff) {
        *(u32 *)((u8 *)p0 + 0x10) = 0x5f5e0ff;
    }
}

void License_Delete(u8 *base, u32 idx) {
    u32 i;
    u32 n;
    TrackRecord *t;
    TrackRecord *e;
    MI_CpuFill8(base + idx * 0x18, 0, 0x18);
    n = idx + 1;
    t = (*(UnkStruct_0201597c_g * *)&gGameData)->s1;
    for (i = 0; i < 0x18; i++) {
        e = &t[i];
        if (n == e->license) {
            e->frames = 0;
            e->license = 0;
            e->character = 0;
        }
        if (n == e[0x18].license) {
            e[0x18].frames = 0;
            e[0x18].license = 0;
            e[0x18].character = 0;
        }
    }
}
#pragma thumb reset

struct UnkStruct_020159d0;
struct UnkPool_020159d0;

extern "C" {
}

#pragma thumb on
#pragma opt_common_subs off

struct UnkItem_020159d0 {
    u8 d[0x60];
    void init() { ((void * (*)(void *, s32, u32))memset)(this, 0, 0x60); }
};

struct UnkItemPair_020159d0 {
    UnkItem_020159d0 a;
    UnkItem_020159d0 b;
    void init() { a.init(); b.init(); }
};

struct UnkSub10_020159d0 {
    u8 hdr[0x48];
    UnkItemPair_020159d0 items;
    void init() { ((UnkItemPair_020159d0 *)((u32)&items))->init(); }
};

struct UnkPool_020159d0 {
    void *vt;
    void *buf;
    u32 size;
    u8 fc;
    UnkPool_020159d0(void *b, u32 n) { vt = SaveBlock_vtable; buf = b; size = n; fc = 0; }
    void *operator new(unsigned long n) { return _Znwm(n); }
};

struct UnkObj1488_020159d0 {
    void *vt;
    void *f4;
    void init() { UnkObj1488_020159d0 *t = this; t->vt = FriendRosterAdapter_vtable; t->f4 = 0; }
};

struct UnkSub5ac_020159d0 {
    u16 f0;
    u8 pad2[0x18 - 2];
    s32 f18;
    s32 f1c;
    void init() { f0 = 0; f18 = 0; f1c = 0; }
};

struct UnkStruct_020159d0 {
    s32 f0;
    UnkPool_020159d0 *f4;
    UnkPool_020159d0 *f8;
    UnkPool_020159d0 *fc;
    UnkSub10_020159d0 s10;      /* 0x10 */
    u8 f118[0x26c - 0x118];     /* 0x118 */
    u8 f26c[0x5ac - 0x26c];
    UnkSub5ac_020159d0 s5ac;
    u8 pad5cc[0xc08 - 0x5cc];
    u8 fc08[0x1410 - 0xc08];
    u8 f1410;
    u8 pad1411[3];
    void *f1414;
    void *f1418[3];
    void *f1424[24];
    u8 f1484;
    u8 f1485;
    u8 pad1486[2];
    UnkObj1488_020159d0 s1488;
};

extern "C" UnkStruct_020159d0 *GameData_ctor(UnkStruct_020159d0 *p, u8 arg) {
    u32 i;
    ((UnkSub10_020159d0 *)((u32)&p->s10))->init();
    p->s5ac.init();
    p->s1488.init();
    GameData_ResetRaceSetup((UnkStruct_02015f1c *)p);
    p->f0 = 0;
    p->f1410 = arg;
    MI_CpuFill8(&p->s10, 0, 0x48);
    p->f4 = new UnkPool_020159d0(&p->s10, 0x108);
    p->f8 = new UnkPool_020159d0(p->f118, 0x9b4);
    p->fc = new UnkPool_020159d0(p->fc08, 0x802);
    p->f1414 = (void *)SaveCard_RegisterBlock(gSaveCard, (UnkStruct_02006384_Obj *)p->f4);
    for (i = 0; i < 3; i++) {
        p->f1418[i] = (void *)SaveCard_RegisterBlock(gSaveCard, (UnkStruct_02006384_Obj *)p->f8);
    }
    for (i = 0; i < 24; i++) {
        p->f1424[i] = (void *)SaveCard_RegisterBlock(gSaveCard, (UnkStruct_02006384_Obj *)p->fc);
    }
    ((void (*)(void *))SaveCard_unk_020069f8)(gSaveCard);
    p->f1484 = 0;
    p->f1485 = 0;
    p->s1488.f4 = p->f26c;
    return p;
}

#pragma opt_common_subs reset

void FriendRosterAdapter_dtor(void) {
}

BOOL GameData_CheckSave(GameData *p) {
    s32 r = 0;
    int err;
    if (!SaveCard_IsReady((s32)gSaveCard) || !SaveCard_Probe(gSaveCard)) {
        r = -1;
    }
    if (r >= 0) {
        if (!SaveCard_CheckSignatures(gSaveCard)) {
            r = -4;
        } else {
            err = SaveCard_VerifyBlock((Obj_02006620_SaveCard_VerifyBlock *)gSaveCard, p->mainBlockId);
            if (err == 0 && p->isSavingDisabled == 0 && SaveCard_BeginLoad((UnkStruct_02006724_SaveCard_BeginLoad *)gSaveCard, p->mainBlockId)) {
                while (SaveCard_UpdateLoad((UnkStruct_020067c8 *)gSaveCard)) {}
            }
            if (err != 0) r = -3;
        }
    }
    p->lastSaveResult = r;
    return r >= 0;
}

s32 GameData_FormatSave(GameData *p) {
    s32 r = 0;
    u32 i;
    if (p->isSavingDisabled == 0) {
        if (SaveCard_HasError((s32)gSaveCard)) {
            r = -2;
        } else if (!SaveCard_WriteSignatures((UnkStruct_02006570 *)gSaveCard)) {
            r = -2;
        } else {
            MI_CpuFill8(((u8 *)&p->licenses), 0, 0x48);
            SaveCard_BeginSave((Obj_02006868_SaveCard_BeginSave *)gSaveCard, p->mainBlockId);
            while (SaveCard_UpdateSave(gSaveCard)) {}
            if (SaveCard_HasError((s32)gSaveCard)) {
                r = -2;
            } else {
                for (i = 0; i < 3 && r >= 0; i++) {
                    SaveCard_BeginSave((Obj_02006868_SaveCard_BeginSave *)gSaveCard, p->licenseDataBlockIds[i]);
                    while (SaveCard_UpdateSave(gSaveCard)) {}
                    if (SaveCard_HasError((s32)gSaveCard)) r = -2;
                }
            }
        }
    }
    return r;
}

BOOL GameData_LoadLicenses(GameData *p) {
    BOOL r;
    if (p->isSavingDisabled == 0) {
        r = SaveCard_BeginLoad((UnkStruct_02006724_SaveCard_BeginLoad *)gSaveCard, p->mainBlockId);
        if (r) {
            while (SaveCard_UpdateLoad((UnkStruct_020067c8 *)gSaveCard)) {}
        }
        return r;
    }
    return FALSE;
}

BOOL GameData_SaveLicenses(GameData *p) {
    BOOL r;
    if (p->isSavingDisabled == 0) {
        r = SaveCard_BeginSave((Obj_02006868_SaveCard_BeginSave *)gSaveCard, p->mainBlockId);
        if (r) {
            while (SaveCard_UpdateSave(gSaveCard)) {}
        }
        return r;
    }
    return FALSE;
}

BOOL GameData_LoadLicenseData(GameData *p) {
    BOOL r;
    if (p->isSavingDisabled == 0) {
        r = SaveCard_BeginLoad((UnkStruct_02006724_SaveCard_BeginLoad *)gSaveCard, p->licenseDataBlockIds[p->currentLicense]);
        if (r) {
            while (SaveCard_UpdateLoad((UnkStruct_020067c8 *)gSaveCard)) {}
        }
        return r;
    }
    return FALSE;
}
#pragma thumb reset

struct UnkClass_02015ce0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual BOOL v4();
};

#pragma thumb on
extern "C" BOOL GameData_SaveLicenseData(UnkStruct_Save *p) {
    BOOL r;
    if (p->flag == 0) {
        if (((UnkClass_02015ce0 *)p->obj)->v4()) {
            r = SaveCard_BeginSave((Obj_02006868_SaveCard_BeginSave *)gSaveCard, p->slots[p->cur]);
            if (r) {
                while (SaveCard_UpdateSave(gSaveCard)) {}
            }
            return r;
        }
        return TRUE;
    }
    return FALSE;
}

s32 SaveBlock_IsDirty(u8 *p0) {
    return *(u8 *)((u8 *)p0 + 0xc);
}

BOOL GameData_LoadGhost(GameData *p) {
    BOOL r;
    if (p->isSavingDisabled == 0) {
        r = SaveCard_BeginLoad((UnkStruct_02006724_SaveCard_BeginLoad *)gSaveCard, p->ghostBlockIds[p->currentGhostTrack]);
        if (r) {
            while (SaveCard_UpdateLoad((UnkStruct_020067c8 *)gSaveCard)) {}
        }
        return r;
    }
    return FALSE;
}

BOOL GameData_SaveGhost(GameData *p) {
    BOOL r;
    if (p->isSavingDisabled == 0) {
        r = SaveCard_BeginSave((Obj_02006868_SaveCard_BeginSave *)gSaveCard, p->ghostBlockIds[p->currentGhostTrack]);
        if (r) {
            while (SaveCard_UpdateSave(gSaveCard)) {}
        }
        return r;
    }
    return FALSE;
}

void GameData_InitLicense(GameData *o, s32 i)
{
    o->licenses[i].name[0] = 0;
    o->licenses[i].rank = 0;
    o->licenses[i].badge = 0;
    o->licenses[i].racePoints = 0;
    o->licenses[i].segaMiles = 0;
    GameData_ResetLicenseData(o);
}

void SaveBlock_SetDirty(u8 *p0) {
    *(u8 *)((u8 *)p0 + 0xc) = 1;
}

void GameData_SetLicenseDataDirty(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x1410) == 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)p0 + 0x8) + 0x18))(*(u32 *)((u8 *)p0 + 0x8), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)p0 + 0x8) + 0x18));
    }
}

void GameData_SetWfcDataDirty(s32 p0) {
    if (*(u8 *)((u8 *)p0 + 0x1410) == 0) {
        *(u8 *)((u8 *)p0 + 0x1412) = 1;
    }
}

s32 GameData_IsLicenseSavePending(s32 p0) {
    return *(u8 *)((u8 *)p0 + 0x1411);
}

s32 GameData_IsWfcDataDirty(s32 p0) {
    return *(u8 *)((u8 *)p0 + 0x1412);
}

void GameData_ClearLicenseSavePending(s32 p0) {
    *(u8 *)((u8 *)p0 + 0x1411) = 0;
}

void GameData_ClearWfcDataDirty(s32 p0) {
    *(u8 *)((u8 *)p0 + 0x1412) = 0;
}

#pragma thumb reset

static inline void Clear(void *p, u8 v, u32 n)
{
    u8 *q;
    u32 c;
    q = (u8 *)p;
    c = n;
    do {
        *q++ = v;
    } while (--c != 0);
}

#pragma thumb on
#pragma opt_propagation off

void GameData_ResetLicenseData(GameData *o)
{
    UnkG_02015e34 *g;
    UnkSub_02015e34 *s;
    u8 *t;
    u8 z;
    u32 i;

    z = 0;
    o->isLicenseSavePending = z;
    o->isWfcDataDirty = z;
    MIi_CpuClearFast(0, o->options.unk_0, 0x9b4);
    o->options.unk_2 = 2;
    SaveData_Reset((SaveData *)((u8 *)&o->saveData));
    g = (UnkG_02015e34 *)gGameData;
    s = &g->f126;
    ((void (*)(void *, s32, u32))memset)(s, 0, 0x30);
    Clear(s->f30, z, sizeof(s->f30));
    t = s->f48;
    t[0] = 0;
    t[1] = 0;
    t[2] = 0;
    o->options.controlMethod = 0;
    o->options.rumble = 1;
    o->options.musicVol = 10;
    o->options.fxVol = 10;
    o->options.lapCount = 3;
    o->options.racerCount = 6;
    o->options.aiDifficulty = 0;
    o->options.pickupsEnabled = 1;
    o->options.trapsEnabled = 1;
    DWC_CreateUserData((s32)&o->friendRoster);
    o->friendRoster.ownFriendKey = DWC_CreateFriendKey((u8 *)&o->friendRoster);
    i = 0;
    do {
        if (((BOOL (*)(DWCFriendData *))DWC_IsValidFriendData)(&o->friendRoster.friends[i]) && DWCi_Acc_IsMutualBuddy((s32)&o->friendRoster.friends[i])) {
            DWCi_Acc_ClearBuddyFlags((s32)&o->friendRoster.friends[i]);
        }
    } while (++i < 0x40);
    ((void (*)(FriendRoster *))DWC_ClearDirtyFlag)(&o->friendRoster);
}

#pragma thumb reset
#pragma opt_propagation reset

#pragma thumb on

void GameData_ResetRaceSetup(UnkStruct_02015f1c *p) {
    s32 i;
    s32 t;
    MIi_CpuClearFast(0, p->facc, 0x13c);
    p->fb0c = 6;
    p->fb08 = 0;
    p->fb10 = 0;
    p->fb20 = 0;
    p->fbcf = 1;
    p->fbd0 = 0;
    p->fb18 = 1;
    p->fb1c = 1;
    p->fb24[0] = 0;
    p->fb44[0] = 5;
    for (i = 1; i < p->fb0c; i++) {
        p->fb24[i] = 1;
        t = i;
        if (i == 2) t = 0;
        p->fb44[i] = t;
    }
    p->fb84 = 0;
    p->fb88 = 1;
    p->fb8c = 0;
    p->fb90 = -1;
    p->fb94 = 0;
    p->fb98[0] = 0;
    p->fbd6 = 0;
    p->fbe4 = 0;
    for (i = 1; i <= 10; i++) {
        p->fb98[i] = i * 10;
    }
    p->fb14 = 0;
    p->fbc8 = 1;
    p->fbc9 = 1;
    p->fbca = 1;
    p->fbcb = 0;
    p->fbd4 = 0;
    p->fbd5 = 1;
    p->fbd3 = 0;
    p->fadc = 0;
    p->fae0 = 0;
    for (i = 0; i < 4; i++) {
        p->facc[i] = 0;
    }
    p->fbe8 = 0;
}

#pragma thumb reset

struct Sub_t { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void Refresh(); };
struct G_t_GameData_UnlockEverything { u8 pad0[8]; Sub_t *f8; u8 padc[0x1410 - 0xc]; u8 f1410; };
static inline void Dirty(void) { if (!(*(G_t_GameData_UnlockEverything * *)&gGameData)->f1410) { (*(G_t_GameData_UnlockEverything * *)&gGameData)->f8->Refresh(); } }
static inline void SetBit(u8 *bits, s32 i) { bits[(u32)i >> 3] |= (u8)(1 << (i & 7)); }
#pragma thumb on
void GameData_UnlockEverything(GameData *p)
{
    u8 *a;
    s32 i;

    a = p->saveData.ownedRacers;
    for (i = 0; i <= 20; i++) {
        if (i < 20) SetBit(a, i);
        Dirty();
        SaveData_CheckShopChallenges(&p->saveData);
    }
    a = p->saveData.ownedTracks;
    for (i = 0; i < 24; i++) {
        if (i < 24) SetBit(a, i);
        Dirty();
        SaveData_CheckShopChallenges(&p->saveData);
    }
    a = p->saveData.ownedMusic;
    for (i = 0; i < 24; i++) {
        if (i < 24) SetBit(a, i);
        Dirty();
        SaveData_CheckShopChallenges(&p->saveData);
    }
    for (i = 0; i < 0x37; i++) {
        if (i < 0x37) p->saveData.missions[i] |= 1;
        Dirty();
    }
    for (i = 0; i <= 6; i++) {
        if (i < 6) p->saveData.cups[i] |= 1;
        Dirty();
    }
}
#pragma thumb reset

extern "C" {
struct UnkClass_SaveObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual BOOL v4();
    virtual void v5();
    virtual void v6();
};
static inline void SaveObj_Flush(void) {
    UnkStruct_Save *s = (UnkStruct_Save *)gGameData;
    if (s->flag == 0) {
        ((UnkClass_SaveObj *)s->obj)->v6();
    }
}
static inline void SetBit_GameData_UnlockAllRacers(u8 *bits, int i, int n) {
    if (i < n) {
        bits[(u32)i >> 3] |= (u8)(1 << (i & 7));
    }
    SaveObj_Flush();
}
}

/* Marks the 20 bits at save + 0x1b8, then refreshes the block at save + 0x174. */
#pragma thumb on
#pragma opt_loop_invariants off
extern "C" void GameData_UnlockAllRacers(u8 *p) {
    int i;
    for (i = 0; i <= 0x14; i++) {
        SetBit_GameData_UnlockAllRacers((u8 *)((u32)p + 0x1b8), i, 0x14);
        SaveData_CheckShopChallenges((SaveData *)((u32)p + 0x174));
    }
}
#pragma opt_loop_invariants reset
#pragma thumb reset

struct Sub_020161d4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void Refresh();
};

struct G_020161d4_GameData_UnlockAllTracks {
    u8 pad0[8];
    Sub_020161d4 *f8;
    u8 padc[0x1410 - 0xc];
    u8 f1410;
};

static inline void Dirty_020161d4(void)
{
    if (!(*(G_020161d4_GameData_UnlockAllTracks * *)&gGameData)->f1410) {
        (*(G_020161d4_GameData_UnlockAllTracks * *)&gGameData)->f8->Refresh();
    }
}

static inline void SetBit_020161d4(u8 *bits, s32 i)
{
    bits[(u32)i >> 3] |= (u8)(1 << (i & 7));
}

#pragma thumb on
#pragma opt_propagation off

void GameData_UnlockAllTracks(GameData *p)
{
    s32 i = 0;
    do {
        if (i < 0x18) {
            u8 *bits = p->saveData.ownedTracks;
            SetBit_020161d4(bits, i);
        }
        Dirty_020161d4();
        SaveData_CheckShopChallenges(&p->saveData);
        i++;
    } while (i < 0x18);
}

#pragma opt_propagation reset
#pragma thumb reset

