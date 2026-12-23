#include <nitro/types.h>
#include "w13/rand.h"

typedef struct { fx32 x, y, z; } Vec_0201a424;

typedef struct {
    Vec_0201a424 pos;
    u8 padc[0x20 - 0xc];
} Tri_0201a424;

typedef struct {
    Tri_0201a424 *tris;
} TriTbl_0201a424;

typedef struct {
    u8 pad0[0x2658];
    TriTbl_0201a424 *f2658;
} World_0201a424;

typedef struct {
    u8 pad0[4];
    Vec_0201a424 pos;
    u8 pad10[0x54 - 0x10];
    s32 f54;
    u8 pad58[0x80 - 0x58];
    s32 f80;
} Obj_0201a424;

typedef struct {
    u8 pad0[4];
    Vec_0201a424 pos;
    u8 pad10[0xa80 - 0x10];
    UnkRand_w13 rng;
    u8 pada98[0xacc - 0xa98];
    u8 facc;
} Racer_0201a424;

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    s32 f18;
    u8 pad1c[4];
} Param_0201a424;

typedef struct {
    u8 pad0[0x64];
    s32 f64;
    Obj_0201a424 *f68[64];
    s32 f168;
    Obj_0201a424 *f16c[64];
} Mgr_0201a424;

typedef struct {
    u8 pad0[4];
    Racer_0201a424 *racer;
    u8 pad8[0x44 - 8];
    s32 f44;
    u8 pad48[0x60 - 0x48];
    Obj_0201a424 *f60;
    u8 pad64[0x88 - 0x64];
    s32 f88;
} UnkStruct_0201a424;

extern Param_0201a424 sAiDifficultyParams[];
extern Mgr_0201a424 *gRace;
extern World_0201a424 *gTrack;
fx32 VEC_Mag(const Vec_0201a424 *v);
void VEC_Normalize(const Vec_0201a424 *a, Vec_0201a424 *out);
fx32 VEC_DotProduct(const Vec_0201a424 *a, const Vec_0201a424 *b);
s32 Track_GetNextPathNode(World_0201a424 *w, s32 i);

#define ABS_0201a424(x) ((x) < 0 ? -(x) : (x))

#pragma thumb on
static inline void SetV_0201a424(s32 *out, s32 x, s32 y, s32 z)
{
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void SubV_0201a424(Vec_0201a424 *out, const Vec_0201a424 *a, const Vec_0201a424 *b)
{
    Vec_0201a424 r;
    SetV_0201a424((s32 *)&r, a->x - b->x, a->y - b->y, a->z - b->z);
    out->x = r.x;
    out->y = r.y;
    out->z = r.z;
}

void AiController_FindTarget(UnkStruct_0201a424 *o, s32 mode, s32 id)
{
    Vec_0201a424 t;
    Vec_0201a424 b;
    s32 n;
    fx32 dist;
    fx32 best;
    s32 chance;
    Racer_0201a424 *r;
    s32 i;

    if (mode == 0) {
        chance = (*(Param_0201a424 *)((u32)&sAiDifficultyParams[o->f88])).f14;
        n = gRace->f64;
    } else {
        chance = (*(Param_0201a424 *)((u32)&sAiDifficultyParams[o->f88])).f18;
        n = gRace->f168;
    }
    if (chance <= 0) {
        return;
    }
    r = o->racer;
    if (r->facc != 0 || id == o->f44) {
        return;
    }
    r->rng.x = r->rng.mul * r->rng.x + r->rng.add;
    if ((u32)(((r->rng.x >> 32) * 100) >> 32) >= chance) {
        return;
    }
    best = 0x7fffffff;
    for (i = 0; i < n; i++) {
        Obj_0201a424 *e;
        s32 k;
        if (mode == 0) {
            e = gRace->f68[i];
            k = e->f54;
        } else {
            e = gRace->f16c[i];
            k = e->f80;
        }
        if (k == o->f44) {
            SubV_0201a424(&t, &e->pos, &o->racer->pos);
            dist = VEC_Mag(&t);
            if (dist < best) {
                s32 j;
                for (j = 0; j < 3; j++) {
                    k = Track_GetNextPathNode(gTrack, k);
                }
                SubV_0201a424(&b, &gTrack->f2658->tris[k].pos, &e->pos);
                VEC_Normalize(&t, &t);
                VEC_Normalize(&b, &b);
                if (ABS_0201a424(VEC_DotProduct(&t, &b)) > 0xb50) {
                    o->f60 = e;
                    best = dist;
                }
            }
        }
    }
}
#pragma thumb reset
