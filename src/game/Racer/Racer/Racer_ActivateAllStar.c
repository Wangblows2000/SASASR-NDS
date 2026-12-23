#include <nitro/types.h>

typedef struct { fx32 x, y, z; } Vec_0202a7d4;

static inline void VSet_0202a7d4(s32 *p, fx32 x, fx32 y, fx32 z)
{
    p[0] = x;
    p[1] = y;
    p[2] = z;
}

static inline void VCopy_0202a7d4(s32 *d, const s32 *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

typedef struct {
    u8 pad0[4];
    u8 b4;
    u8 pad5[0x194 - 5];
    Vec_0202a7d4 v;
    s32 f1a0;
    u8 pad1a4[8];
    u16 h1ac;
} UnkSub_0202a7d4;

typedef struct {
    u8 pad0[0x18];
    s32 f18;
    s32 f1c;
    u8 pad20[8];
} UnkEnt_0202a7d4;

typedef struct {
    s32 cur;
    u8 pad4[8];
    UnkEnt_0202a7d4 *tab;
} UnkG_0202a7d4;

typedef struct UnkObj_0202a7d4 {
    u8 pad0[0x72c];
    s32 f72c;
    u8 pad730[0x768 - 0x730];
    UnkSub_0202a7d4 *f768;
    u8 pad76c[0x774 - 0x76c];
    s32 f774;
    u8 pad778[0x7a4 - 0x778];
    u16 h7a4;
    u8 pad7a6[0x7b4 - 0x7a6];
    u8 sub[0x30];
    s32 f7e4;
    u8 pad7e8[0x814 - 0x7e8];
    s32 f814;
    u8 pad818[0x824 - 0x818];
    s32 f824;
    s32 f828;
    u32 f82c;
    u8 pad830[4];
    s32 f834;
    u8 pad838[4];
    s32 f83c;
    u8 pad840[0x854 - 0x840];
    s32 f854;
    u8 pad858[0x91c - 0x858];
    s32 f91c;
    u8 pad920[0x938 - 0x920];
    s32 f938;
    u8 pad93c[0x958 - 0x93c];
    s32 f958;
    s32 f95c;
} UnkObj_0202a7d4;

typedef struct {
    u8 pad0[0x48];
    struct { u8 pad[0x24]; UnkObj_0202a7d4 *f24; } *f48;
    void *f4c;
    u8 pad50[0x774 - 0x50];
    s32 f774;
} UnkG2_0202a7d4;

typedef struct {
    u8 pad0[0x14];
    s32 f14;
} UnkCfg_0202a7d4;

extern UnkCfg_0202a7d4 sRacerShared;
extern UnkG_0202a7d4 *gTrackTable;
extern u8 *gGameData;
extern UnkG2_0202a7d4 *gRace;
extern UnkObj_0202a7d4 *gRacers[];

void Racer_SetDriveState(UnkObj_0202a7d4 *o, s32 n);
void STAudio_Play(u32 hash, s32 a, s32 b);
void RacerCounters_Add(void *p, s32 a, s32 b);
void SaveData_UnlockChallenge(void *p, s32 id);
void Trail_Reset(UnkSub_0202a7d4 *p);
BOOL Pickup_IsAllStarAttack(s32 st);
void Hud_ShowAllStarOverlay(void *p);

static inline void FxMulI_0202a7d4(s32 *r, s32 a, s32 b)
{
    *r = (a * b) >> 12;
}

#pragma thumb on
#pragma opt_propagation off
void Racer_ActivateAllStar(UnkObj_0202a7d4 *o)
{
    Vec_0202a7d4 a;
    s32 t;
    s32 i;
    s32 one;

    o->f958 = 600;
    o->f91c = o->f72c;
    one = 0x1000;
    if (o->f854 < one) {
        o->f854 = one;
    }
    FxMulI_0202a7d4((s32 *)&t, one, o->f72c / 4);
    if (o->f91c < t) {
        o->f91c = t;
    }
    Racer_SetDriveState(o, 1);
    if (sRacerShared.f14 != 0 && o->f814 != 2) {
        o->f91c += 2500;
        if (o->f91c > o->f72c) {
            o->f91c = o->f72c;
        }
    }
    if (o->f834 == 0) {
        STAudio_Play(0xcb11cc6a, 0, 0);
    }
    VSet_0202a7d4((s32 *)&a, 0, 0, 0);
    RacerCounters_Add(o->sub, 0xb, 1);
    switch (o->f83c) {
    case 0:
        if (o->f834 == 0) {
            UnkEnt_0202a7d4 *e = &gTrackTable->tab[gTrackTable->cur];
            if (e->f18 == 0 && e->f1c == 0 && o->f7e4 >= 2) {
                SaveData_UnlockChallenge(gGameData + 0x174, 0x2a);
            }
        }
    case 6: {
        Vec_0202a7d4 b;
        o->f938 = 0x16;
        VSet_0202a7d4((s32 *)&b, 0, 0x14000, 0);
        o->f768->b4 = 1;
        VCopy_0202a7d4((s32 *)&a, (s32 *)&b);
        {
            UnkSub_0202a7d4 *s = o->f768;
            s->v.x = a.x;
            s->v.y = a.y;
            s->v.z = a.z;
        }
        o->f768->h1ac = 0x3ff;
        o->f768->f1a0 = 0x1f;
        Trail_Reset(o->f768);
        break;
    }
    case 1:
    case 9:
    case 13:
    case 14:
    case 18:
        o->f938 = 0x14;
        break;
    case 2:
    case 12:
        o->f938 = 0x15;
        if (gRace->f774 > 0) {
        i = 0;
        do {
            UnkObj_0202a7d4 *e = gRacers[i];
            if (e->f958 <= 0) {
                if (o->f83c == 0xc) {
                    e->f95c = 600;
                    e->h7a4 = 0x3c1f;
                } else {
                    e->f95c = 600;
                    e->h7a4 = 0x3ff;
                }
            }
        } while (++i < gRace->f774);
        }
        break;
    case 10:
        o->f958 = 900;
        o->f938 = 0x17;
        break;
    case 17:
        o->f938 = 0x18;
        break;
    case 8:
        o->f938 = 0x19;
        break;
    case 4:
        o->f958 = 900;
        o->f938 = 0x1a;
        break;
    case 11:
        o->f958 = 900;
        o->f938 = 0x1b;
        break;
    case 16:
        o->f938 = 0x1c;
        break;
    case 7: {
        Vec_0202a7d4 c;
        o->f938 = 0x1d;
        o->f768->b4 = 1;
        VSet_0202a7d4((s32 *)&c, 0, 0x14000, 0);
        VCopy_0202a7d4((s32 *)&a, (s32 *)&c);
        {
            UnkSub_0202a7d4 *s = o->f768;
            s->v.x = a.x;
            s->v.y = a.y;
            s->v.z = a.z;
        }
        o->f768->h1ac = 0x3e0;
        o->f768->f1a0 = 0x1f;
        Trail_Reset(o->f768);
        break;
    }
    case 5:
        o->f938 = 0x1e;
        break;
    case 3:
        o->f938 = 0x1f;
        break;
    case 19:
        o->f938 = 0x20;
        break;
    case 15:
        o->f938 = 0x14;
        o->f82c = 0x52f663f9;
        o->f824 = 0x23;
        o->f828 = 0x4b;
        break;
    default:
        o->f938 = 0x14;
        break;
    }
    if (Pickup_IsAllStarAttack(o->f938)) {
        UnkG2_0202a7d4 *g = gRace;
        if (g->f48->f24 == o) {
            Hud_ShowAllStarOverlay(g->f4c);
        }
    }
}
#pragma thumb reset
