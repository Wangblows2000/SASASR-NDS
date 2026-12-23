// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>
#ifdef PLATFORM_DC
#include "local_session.h"
#endif
#include "base.h"

extern "C" {
u32 strlen(const char *s);
void memcpy(void *dst, const void *src, u32 n);
void SaveData_SetMaxU8(void *a, void *b, u8 c);
void ResultList_RankByPoints(void *list);
BOOL RaceResults_AddWin(void *p, u32 id);
u32 Character_GetRival(u32 id);
void SaveData_SetCupRank(void *o, s32 idx, u32 val);
void SaveData_IncrementU8(void *p, u8 *q);
void SaveData_UnlockChallenge(void *p, s32 v);
u32 RaceResults_GetPointsForRank(u32 a, u32 b);
extern u8 *gRacers[];
}

struct UnkStr_020200d4 {
    char s[11];
    const char *Get() const { return s; }
    void Set(const char *src) {
        s32 len = strlen(src);
        if (len > 10) {
            len = 10;
        } else if (len == 0) {
            s[0] = 0;
            return;
        }
        memcpy(s, src, len);
        s[len] = 0;
    }
};

struct UnkSave_020200d4 {
    u8 pad[0xc0];
    u8 arr[0x32];
    u8 f0f2;
    void Add(u32 i, u8 v) { SaveData_SetMaxU8(this, &arr[i], v); }
};

struct UnkG_020200d4_RaceResults_AccumulateRace {
    u8 pad[0x174];
    UnkSave_020200d4 save;
    u8 pad2[0xb08 - 0x174 - sizeof(UnkSave_020200d4)];
    u32 fb08;
};

extern "C" UnkG_020200d4_RaceResults_AccumulateRace *gGameData;

struct UnkItem_020200d4 {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u8 flag;
    UnkStr_020200d4 name;
    u32 e;
    const char *GetName() const { return name.Get(); }
    void SetName(const char *src) { name.Set(src); }
};

struct UnkList_020200d4 {
    u32 count;
    UnkItem_020200d4 item[6];

    u32 GetA(u32 i) const { return i < count ? item[i].a : 0; }
    u32 GetB(u32 i) const { return i < count ? item[i].b : 0; }
    u32 GetC(u32 i) const { return i < count ? item[i].c : 0; }
    u32 GetD(u32 i) const { return i < count ? item[i].d : 0; }
    BOOL GetFlag(u32 i) const { return i < count ? item[i].flag : 0; }
    const char *GetName(u32 i) const { if (i < count) return item[i].GetName(); return 0; }
    u32 GetE(u32 i) const { return i < count ? item[i].e : 0; }
    void SetD(u32 i, u32 v) { if (i < count) item[i].d = v; }

    UnkList_020200d4 &operator=(const UnkList_020200d4 &o) {
        if (this != &o) {
            u32 i;
            count = o.count;
            for (i = 0; i < count; i++) {
                item[i].a = o.GetA(i);
                item[i].c = o.GetC(i);
                item[i].b = o.GetB(i);
                item[i].d = o.GetD(i);
                item[i].SetName(o.GetName(i));
                item[i].e = o.GetE(i);
            }
        }
        return *this;
    }

    void Copy(const UnkList_020200d4 &o, int cnt) {
        if (this != &o) {
            u32 i;
            count = cnt;
            for (i = 0; i < count; i++) {
                item[i].a = o.GetA(i);
                item[i].c = o.GetC(i);
                item[i].b = o.GetB(i);
                item[i].d = o.GetD(i);
                item[i].SetName(o.GetName(i));
                item[i].e = o.GetE(i);
            }
        }
    }
};

struct UnkObj_020200d4_RaceResults_AccumulateRace {
    u8 pad0[0x24];
    UnkList_020200d4 a;      /* 0x24 */
    UnkList_020200d4 b;      /* 0xe8 */
    UnkList_020200d4 c;      /* 0x1ac */
    UnkList_020200d4 d;      /* 0x270 */
    u8 pad334[0x338 - 0x334];
    u32 f338;
    u32 f33c;
    u32 f340;
    u32 f344;
    u32 f348;
};

#pragma thumb on

static inline void Check_020200d4(UnkSave_020200d4 *s) {
    SaveData_IncrementU8(s, &s->f0f2);
    if (s->f0f2 >= 10) {
        SaveData_UnlockChallenge(s, 9);
    }
}

static inline BOOL func_020200d4_inl(void) {
    BOOL r;
    switch (gGameData->fb08) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
    case 8: case 9: case 10: case 11: case 16:
        r = FALSE;
        break;
    case 12: case 13: case 14: case 15:
        r = TRUE;
        break;
    default:
        r = FALSE;
        break;
    }
    return r;
}

extern "C" u32 RaceResults_AccumulateRace(UnkObj_020200d4_RaceResults_AccumulateRace *o, BOOL arg) {
    BOOL flag;
    int n;
    u32 i;

    o->b = o->a;
    flag = func_020200d4_inl();
    n = o->a.count;
    if (o->f33c == 0) {
        o->c.Copy(o->a, n);
    } else {
        o->d = o->c;
        for (i = 0; i < n; i++) {
            u32 cd = o->c.GetD(i);
            u32 v = cd + o->a.GetD(i);
            o->c.SetD(i, v);
            if (gGameData->fb08 == 0 && o->f338 == 4 &&
                *(u32 *)(gRacers[i] + 0x834) == 0) {
                gGameData->save.Add(o->f340, v);
            }
        }
        ResultList_RankByPoints(&o->c);
    }
    if (flag && arg == 0) {
        for (i = 0; i < n; i++) {
            if (o->a.GetC(i) == 0) {
                RaceResults_AddWin(o, o->a.GetE(i));
            }
        }
    }
#ifdef PLATFORM_DC
    u32 own = LocalSession_BestHuman();
#else
#define own 0
#endif
    if (o->a.GetFlag(own)) {
        u32 j;
        u32 c0 = o->a.GetC(own);
        u32 id = Character_GetRival(o->a.GetA(own));
        for (j = 0; j < n; j++) {
            if (id == o->a.GetA(j)) {
                if (o->a.GetC(j) > c0) {
                    o->f348++;
                }
                break;
            }
        }
    }
    if (o->f33c == 3 && o->f338 == 4 && o->a.GetFlag(0)) {
        SaveData_SetCupRank(&gGameData->save, o->f340, (u8)o->c.GetC(0));
        Check_020200d4(&gGameData->save);
        {
            u32 m = RaceResults_GetPointsForRank(o->c.count, 0);
            m *= o->f338;
            u32 d = o->c.GetD(0);
            if (d == m) {
                SaveData_UnlockChallenge(&gGameData->save, 7);
            }
        }
    }
    return o->f33c;
}

#pragma thumb reset
