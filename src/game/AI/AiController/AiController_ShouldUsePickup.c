#include <nitro/types.h>

typedef struct {
    u64 x;
    u64 mul;
    u64 add;
} Rng_0201a75c;

typedef struct Racer_0201a75c Racer_0201a75c;

typedef struct {
    u8 pad0[0x8c];
    s32 f8c;
} Ctl_0201a75c;

struct Racer_0201a75c {
    u8 pad0[0x120];
    u8 f120;
    u8 pad121[0x6a0 - 0x121];
    Ctl_0201a75c *f6a0;
    u8 pad6a4[0x814 - 0x6a4];
    s32 f814;
    u8 pad818[0x834 - 0x818];
    s32 f834;
    u8 pad838[0x878 - 0x838];
    s32 f878;
    u8 pad87c[0x8a0 - 0x87c];
    s32 f8a0;
    u8 pad8a4[0x938 - 0x8a4];
    s32 f938;
    u8 pad93c[0xa80 - 0x93c];
    Rng_0201a75c rng;
    u8 pada98[0xad0 - 0xa98];
    s32 fad0;
    u8 padad4[0xb50 - 0xad4];
    s32 fb50;
    u8 padb54[0xb58 - 0xb54];
    s32 fb58;
};

typedef struct {
    u8 pad0[0x1a];
    u16 lo : 5;
    u16 attr : 4;
    u16 hi : 7;
    u8 pad1c[0x20 - 0x1c];
} Tri_0201a75c;

typedef struct {
    Tri_0201a75c *tris;
} TriTbl_0201a75c;

typedef struct {
    u8 pad0[0x2658];
    TriTbl_0201a75c *f2658;
} World_0201a75c;

typedef struct {
    u8 pad0[0x774];
    s32 f774;
} Mgr_0201a75c;

typedef struct {
    u8 pad0[4];
    Racer_0201a75c *f4;
    u8 pad8[0x7c - 8];
    s32 f7c;
    u8 pad80[0x88 - 0x80];
    s32 f88;
    u8 pad8c[0x94 - 0x8c];
    s32 f94;
} UnkStruct_0201a75c;

extern Mgr_0201a75c *gRace;
extern World_0201a75c *gTrack;
extern Racer_0201a75c *gRacers[];

void AiController_ResetPickupDelay(UnkStruct_0201a75c *p);
BOOL AiController_IsRacerInRange(UnkStruct_0201a75c *p, fx32 *a, fx32 *b);

static inline u32 Rand_0201a75c(Rng_0201a75c *c, u32 max)
{
    c->x = c->mul * c->x + c->add;
    if (max == 0) {
        return (u32)(c->x >> 32);
    }
    return (u32)(((c->x >> 32) * max) >> 32);
}

static inline void TryBoost_0201a75c(UnkStruct_0201a75c *p)
{
    Racer_0201a75c *r;
    if (p->f88 == 2) {
        r = p->f4;
        if (r->fb58 < gRace->f774 - 2 && Rand_0201a75c(&r->rng, 100) < 20) {
            p->f94 = 2;
        }
    }
}

/* 0 = plain, 1/2 = attribute bit that blocks the action; re-read per test. */
static inline s32 GetBlock_0201a75c(World_0201a75c *w, s32 i)
{
    if (w->f2658->tris[i].attr & 1) {
        return 1;
    }
    if (w->f2658->tris[i].attr & 2) {
        return 2;
    }
    return 0;
}

#pragma thumb on

BOOL AiController_ShouldUsePickup(UnkStruct_0201a75c *p)
{
    Racer_0201a75c *racer = p->f4;
    s32 st = racer->f938;
    BOOL ret;

    if (racer->f878 == 0 || st == 0) {
        return FALSE;
    }
    if (racer->f120 == 0 && racer->fad0 != 0) {
        return FALSE;
    }
    ret = FALSE;
    switch (st) {
    case 1:
    case 2:
        if (racer->f814 == 0 && GetBlock_0201a75c(gTrack, racer->fb50) == 0) {
            ret = TRUE;
        }
        break;
    case 6:
    case 8:
    case 14:
        p->f7c++;
        if (p->f7c > 30) {
            TryBoost_0201a75c(p);
            ret = FALSE;
            p->f7c = 0;
        } else {
            ret = TRUE;
        }
        break;
    case 13:
    case 15:
        if (racer->f120 != 0) {
            ret = TRUE;
        }
        break;
    case 5: {
        TryBoost_0201a75c(p);
        {
            fx32 a;
            fx32 b;
            b = 0xb33;
            a = 0x3e8000;
            if (AiController_IsRacerInRange(p, &a, &b)) {
                ret = TRUE;
            }
        }
        break;
    }
    case 3:
        ret = TRUE;
        break;
    case 7:
    case 10: {
        Racer_0201a75c *found;
        s32 rank;
        s32 i;
        s32 n;
        TryBoost_0201a75c(p);
        racer = p->f4;
        rank = racer->fb58;
        if (rank <= 1 && p->f94 == 0) {
            break;
        }
        ret = TRUE;
        if (p->f94 != 0) {
            break;
        }
        found = NULL;
        i = 0;
        n = gRace->f774;
        for (; i < n; i++) {
            Racer_0201a75c *e = gRacers[i];
            if (e != racer && e->fb58 == rank - 1) {
                found = e;
                break;
            }
        }
        if (found == NULL) {
            break;
        }
        if (found->f8a0 < 400) {
            ret = FALSE;
            AiController_ResetPickupDelay(p);
            break;
        }
        if (found->f834 == 1 && found->f6a0->f8c == 2 && Rand_0201a75c(&racer->rng, 100) < 50) {
            ret = FALSE;
            AiController_ResetPickupDelay(p);
        }
        break;
    }
    case 9:
        if (racer->fb58 > 1) {
            ret = TRUE;
        }
        break;
    case 19:
        ret = FALSE;
        break;
    case 4:
    case 23:
    case 29: {
        fx32 a;
        fx32 b;
        b = -0x1000;
        a = 0xbe000;
        if (AiController_IsRacerInRange(p, &a, &b)) {
            ret = TRUE;
        }
        break;
    }
    case 11:
    case 12: {
        TryBoost_0201a75c(p);
        {
            fx32 a;
            fx32 b;
            b = 0xb33;
            a = 0x2ee000;
            if (AiController_IsRacerInRange(p, &a, &b)) {
                ret = TRUE;
            }
        }
        break;
    }
    case 22:
    case 24:
    case 28:
    case 30:
    case 32:
        if (racer->f814 == 0 && GetBlock_0201a75c(gTrack, racer->fb50) == 0) {
            ret = TRUE;
        }
        break;
    case 25:
    case 26:
    case 27: {
        fx32 a;
        fx32 b;
        b = 0x800;
        a = 0x4b0000;
        if (AiController_IsRacerInRange(p, &a, &b)) {
            ret = TRUE;
        }
        break;
    }
    case 20:
    case 21:
        ret = FALSE;
        break;
    default:
        ret = TRUE;
        break;
    }
    return ret;
}

#pragma thumb reset
