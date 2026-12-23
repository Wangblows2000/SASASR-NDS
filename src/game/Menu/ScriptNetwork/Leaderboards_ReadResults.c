// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

extern "C" char *strcpy(char *d, const char *s);

struct UnkId_0204ec54 {
    u32 v;
    UnkId_0204ec54() {}
    UnkId_0204ec54(const UnkId_0204ec54 &o) : v(o.v) {}
};

struct UnkEnt_0204ec54 {
    s32 f0;
    char f4[0xb];
    char f0f[0xb];
    char f1a[0x10];
    UnkId_0204ec54 f2c;
    u8 f30;
    u8 f31;
    u32 f34;
    u32 f38;
    u32 f3c;

    UnkEnt_0204ec54 &operator=(const UnkEnt_0204ec54 &s) {
        if (this != &s) {
            strcpy(f4, s.f4);
            strcpy(f1a, s.f1a);
            strcpy(f0f, s.f0f);
            f3c = s.f3c;
            f30 = s.f30;
            s32 v = s.f0;
            if (v < 0x14) {
                f0 = v;
            }
            f31 = s.f31;
            f38 = s.f38;
            f34 = s.f34;
        }
        return *this;
    }
};

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    void *f18;
} UnkInfo_0204ec54;

typedef struct {
    u8 pad[0x1300];
    u32 f1300;
    u8 pad1304[0x14];
    u32 f1318;
    u8 f131c[0xc];
    u32 f1328;
    u32 f132c;
    u32 f1330;
    u8 pad1334[0x14];
    u32 f1348;
} UnkObj_0204ec54;

typedef struct {
    u8 pad[0x26c];
    u8 f26c[4];
} UnkG_0204ec54;

extern "C" {
extern char data_02108628[];
extern char data_0210852c[];
extern char data_02108650[];
extern char data_02108678[];
extern UnkG_0204ec54 *gGameData;
u32 strlen(const char *s);
u32 Hash_Lookup2(const char *s, u32 len, u32 poly);
s32 DWC_RnkResGetRowCount(u32 *count);
s32 DWC_RnkResGetTotal(void *p);
s32 DWC_RnkResGetRow(UnkInfo_0204ec54 *info, u32 i);
void Leaderboards_SetEntry(UnkObj_0204ec54 *o, u32 idx, UnkInfo_0204ec54 *p, u32 val);
void DWC_CreateExchangeToken(void *, void *);
s32 DWC_GetGsProfileId(void *, void *);
void MIi_CpuCopy32(const void *src, void *dst, u32 size);
void qsort(void *base, u32 n, u32 size, s32 (*cmp)(const void *, const void *));
s32 LeaderboardEntry_CompareLastUpdate(const void *, const void *);
void LeaderboardEntry_SetRankText(UnkEnt_0204ec54 *, u32);
u32 Leaderboards_ReadResults(UnkObj_0204ec54 *o);
}

#pragma thumb on
#pragma opt_dead_assignments off
static inline s32 GetId_0204ec54(void) {
    u8 tmp[0xc];
    UnkG_0204ec54 *g = gGameData;
    DWC_CreateExchangeToken(g->f26c, tmp);
    return DWC_GetGsProfileId(g->f26c, tmp);
}

u32 Leaderboards_ReadResults(UnkObj_0204ec54 *o) {
    UnkInfo_0204ec54 info;
    u32 count;
    int k;
    s32 r;
    u32 val;
    u32 prev;
    UnkEnt_0204ec54 *base;
    u32 run;
    u32 t;
    u32 i;
    u32 max;

    if (o->f1300 == 0) {
        base = (UnkEnt_0204ec54 *)o;
    } else if (o->f1300 == 1) {
        base = (UnkEnt_0204ec54 *)((u8 *)o + 0x180);
    } else if (o->f1300 == 2) {
        base = (UnkEnt_0204ec54 *)((u8 *)o + 0x1180);
    } else {
        base = 0;
    }
    o->f1330 = 0;
    switch (DWC_RnkResGetRowCount(&count)) {
    case 0:
        break;
    case 1:
        return 0;
    case 0x10:
        o->f1348 = Hash_Lookup2(data_02108628, strlen(data_02108628), 0x04c11db7);
        return 0;
    case 2:
        o->f1348 = Hash_Lookup2(data_0210852c, strlen(data_0210852c), 0x04c11db7);
        return 0;
    case 0x11:
        o->f1348 = Hash_Lookup2(data_02108650, strlen(data_02108650), 0x04c11db7);
        return 0;
    case 0x12:
        o->f1348 = Hash_Lookup2(data_02108678, strlen(data_02108678), 0x04c11db7);
        return 0;
    }
    switch (DWC_RnkResGetTotal(o->f131c)) {
    case 0:
        break;
    case 1:
        return 0;
    case 0x10:
        return 0;
    case 2:
        return 0;
    case 0x11:
        return 0;
    case 0x12:
        return 0;
    }
    if (o->f1300 == 1) {
        max = 0x40;
    } else {
        max = 6;
    }
    if (count > max) {
        count = max;
    }
    val = 0;
    i = 0;
    prev = 0;
    run = 0;
    for (; i < count; i++) {
        if (DWC_RnkResGetRow(&info, i) != 0) {
            break;
        }
        if (o->f1300 == 2) {
            if (info.f8 == prev) {
                val |= 0x80000000;
                run++;
            } else {
                val = (val & 0x7fffffff) + run + 1;
                prev = info.f8;
                run = 0;
            }
        } else {
            val = info.f0;
        }
        Leaderboards_SetEntry(o, i, &info, val);
    }
    if (o->f1300 <= 1) {
        base->f31 = 1;
    } else if (o->f1300 == 2) {
        r = GetId_0204ec54();
        if (r == 0) {
            r = 0;
        } else if (r == -1) {
            r = 0;
        }
        for (i = 0; i < 6; i++) {
            if (r == base[i].f2c.v) {
                base[i].f31 = 1;
                break;
            }
        }
    }
    t = base->f38;
    if (o->f1300 == 0 && ((base->f3c & 0x7fffffff) == 0 || t == 0)) {
        o->f1328 |= 1 << o->f1300;
    }
    if (o->f1300 <= 1) {
        for (k = 1; k < count; k++) {
            if (t < base[k].f38) {
                break;
            }
            if (t == base[k].f38) {
                break;
            }
        }
        if (k - 1 > 0) {
            UnkEnt_0204ec54 cp = base[0];
            MIi_CpuCopy32(&base[1], &base[0], (k - 1) * sizeof(UnkEnt_0204ec54));
            base[k - 1] = cp;
        }
        {
            int n = k - 1;
            u32 pv;
            u32 rn;
            u32 j;
            UnkEnt_0204ec54 *e;
            o->f1318 = base[n].f3c & 0x7fffffff;
            if (base->f30 != 0) {
                val = base[n].f3c - n - 1;
            } else {
                val = base[n].f3c - n - 2;
            }
            pv = 0;
            rn = 0;
            for (j = 0; j < count; j++) {
                e = &base[j];
                if (pv == e->f38) {
                    val |= 0x80000000;
                    rn++;
                    if (j != 0) {
                        base[j - 1].f3c = val;
                    }
                } else {
                    val = (val & 0x7fffffff) + rn + 1;
                    pv = e->f38;
                    rn = 0;
                }
                e->f3c = val;
            }
        }
    }
    run = 0;
    for (i = 0; i < count; i++) {
        if (base[i].f3c & 0x80000000) {
            run++;
        } else if (run != 0) {
            qsort(&base[i - run], run, sizeof(UnkEnt_0204ec54), LeaderboardEntry_CompareLastUpdate);
            run = 0;
        }
    }
    for (i = 0; i < count; i++) {
        LeaderboardEntry_SetRankText(&base[i], base[i].f3c & 0x7fffffff);
    }
    return count;
}
#pragma thumb reset
