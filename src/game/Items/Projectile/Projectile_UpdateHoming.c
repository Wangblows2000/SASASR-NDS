// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>
#include "w121/fx0201.h"

#define ABS_0201e53c(x) ((x) < 0 ? -(x) : (x))
#define MAX_0201e53c(a, b) ((a) >= (b) ? (a) : (b))

typedef struct {
    s16 v[3];
} SVec_0201e53c;

typedef struct {
    W121Vec pos;
    SVec_0201e53c sv1;
    SVec_0201e53c sv2;
    u8 pad18[0x20 - 0x18];
} Ent_0201e53c;

typedef struct {
    u8 pad0[4];
    W121Vec f4;
    u8 pad10[0x810 - 0x10];
    u8 f810;
    u8 pad811[0xb58 - 0x811];
    s32 fb58;
} Racer_0201e53c;

extern "C" {
extern u8 *gRace;
extern Racer_0201e53c *gRacers[];
extern s16 FX_SinCosTable_[];
extern s16 data_020fe638[];
void Racer_unk_0202b8a8(W121Item *it);
void Projectile_UpdatePathNode(W121Fx *o);
s32 Track_GetPrevPathNode(u8 *g, s32 i);
s32 Track_GetNextPathNode(u8 *g, s32 i);
void MTX_RotZ33_(W121Mtx *m, fx32 s, fx32 c);
void Mtx33_Mul(const W121Mtx *a, const W121Mtx *b, W121Mtx *out);
}

#pragma thumb on

static inline void Load_0201e53c(s32 *out, const SVec_0201e53c *s)
{
    out[0] = s->v[0];
    out[1] = s->v[1];
    out[2] = s->v[2];
}

static inline void ScaleS_0201e53c(s32 *out, const SVec_0201e53c *v, fx32 s)
{
    fx32 z = W121_FxMul(v->v[2], s);
    fx32 y = W121_FxMul(v->v[1], s);
    fx32 x = W121_FxMul(v->v[0], s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline Ent_0201e53c *GetEnt_0201e53c(s32 idx)
{
    return &(**(Ent_0201e53c ***)(gTrack + 0x2658))[idx];
}

void Projectile_UpdateHoming(W121Fx *o)
{
    W121Vec dir;
    W121Vec to;
    W121Vec v;
    W121Vec a;
    W121Vec c;
    W121Mtx m;
    W121Vec pos;
    W121Vec sc;
    W121Vec sd;
    W121Vec diff;
    W121Vec sv1;
    W121Vec q;
    W121Vec q2;
    W121Vec p;
    W121Vec ws;
    W121Vec w;
    W121Vec e;
    s32 idx;
    s32 dx, dy, dz;
    void *self;
    W121Vec acc;
    BOOL hit;
    SVec_0201e53c *s1;
    SVec_0201e53c *s2;
    s32 n;
    fx32 y;
    fx32 z;
    fx32 x;
    s32 i;
    s32 cnt;

    {
        W121Mtx *mp = &o->f10;
        W121Vec *row = &mp->r[2];
        dir = *row;
    }
    if (o->f54 != NULL && o->f54->GetKey() == sProjectileTuning.f7c) {
        Racer_unk_0202b8a8(o->f54);
    }
    if (o->f54 != NULL && (dx = o->f4.x - o->f54->f4.x, dx = ABS_0201e53c(dx),
                           dy = o->f4.y - o->f54->f4.y, dy = ABS_0201e53c(dy),
                           dz = o->f4.z - o->f54->f4.z, dz = ABS_0201e53c(dz),
                           MAX_0201e53c(dx, MAX_0201e53c(dy, dz)) < 0x12c000)) {
        W121Mtx *mp;
        if (o->f54->GetKey() == sProjectileTuning.f7c) {
            mp = &o->f54->fd8;
        } else {
            mp = &o->f54->f10;
        }
        {
            W121Vec *row = &mp->r[1];
            W121_Scale((s32 *)&sc, row, sProjectileTuning.f78);
        }
        W121_Add((s32 *)&pos, &o->f54->f4, &sc);
        W121_Sub((s32 *)&to, &pos, &o->f4);
        VEC_Normalize(&to, &to);
        W121_Sub((s32 *)&diff, &to, &dir);
        W121_Scale((s32 *)&sd, &diff, sProjectileTuning.f34);
        dir.x += sd.x;
        dir.y += sd.y;
        dir.z += sd.z;
        VEC_Normalize(&dir, &dir);
    } else {
        Projectile_UpdatePathNode(o);
        if (o->fdc) {
            idx = Track_GetPrevPathNode(gTrack, Track_GetPrevPathNode(gTrack, o->f9c));
        } else {
            idx = Track_GetNextPathNode(gTrack, Track_GetNextPathNode(gTrack, o->f9c));
        }
        {
            SVec_0201e53c *svp = &GetEnt_0201e53c(idx)->sv1;
            ((s32 *)&sv1)[0] = x = svp->v[0];
            ((s32 *)&sv1)[1] = y = svp->v[1];
            ((s32 *)&sv1)[2] = z = svp->v[2];
            acc.x = W121_FxMul(x, sProjectileTuning.f30);
            acc.y = W121_FxMul(y, sProjectileTuning.f30);
            acc.z = W121_FxMul(z, sProjectileTuning.f30);
        }
        if (o->fac != 0) {
            fx32 r;
            r = FX_Mul(FX_SinCosTable_[((u16)(o->f98 * o->fac) >> 4) * 2 + 1], 0x3c000);
            {
                Ent_0201e53c *ep = GetEnt_0201e53c(idx);
                s1 = &ep->sv1;
                ScaleS_0201e53c((s32 *)&q, s1, r);
            }
            acc.x += q.x;
            acc.y += q.y;
            acc.z += q.z;
            r = FX_Mul(FX_SinCosTable_[((u16)(o->f98 * o->fac) >> 4) * 2], 0x3c000);
            {
                Ent_0201e53c *ep = GetEnt_0201e53c(idx);
                s2 = &ep->sv2;
                ScaleS_0201e53c((s32 *)&q2, s2, r);
            }
            acc.x += q2.x;
            acc.y += q2.y;
            acc.z += q2.z;
        }
        W121_Add((s32 *)&p, &GetEnt_0201e53c(idx)->pos, &acc);
        W121_Sub((s32 *)&v, &p, &o->f4);
        VEC_Normalize(&v, &v);
        W121_Sub((s32 *)&w, &v, &dir);
        W121_Scale((s32 *)&ws, &w, 0x133);
        dir.x += ws.x;
        dir.y += ws.y;
        dir.z += ws.z;
        VEC_Normalize(&dir, &dir);
        if (o->fa0 == 9 && o->f98 < 0x348 && *(s32 *)((u8 *)(self = o->f50) + 0x834) == 1) {
            cnt = 0;
            hit = FALSE;
            n = *(s32 *)(gRace + 0x774);
            for (i = 0; i < n; i++) {
                Racer_0201e53c *r = gRacers[i];
                s32 dx, dy, dz, d;
                if ((void *)r == self) {
                    continue;
                }
                if (!r->f810) {
                    continue;
                }
                dx = o->f4.x - r->f4.x;
                dx = ABS_0201e53c(dx);
                dy = o->f4.y - r->f4.y;
                dy = ABS_0201e53c(dy);
                dz = o->f4.z - r->f4.z;
                dz = ABS_0201e53c(dz);
                d = MAX_0201e53c(dx, MAX_0201e53c(dy, dz));
                if (o->fa8 <= d) {
                    continue;
                }
                cnt++;
                if (r->fb58 == 1) {
                    hit = TRUE;
                }
            }
            if (hit || cnt >= 3) {
                Projectile_Explode(o, 1);
                o->f98 = 0;
            }
        }
    }
    W121_Scale((s32 *)&e, &dir, o->f84);
    o->f4.x += e.x;
    o->f4.y += e.y;
    o->f4.z += e.z;
    if (o->f84 < sProjectileTuning.f2c) {
        o->f84 += 0x800;
    }
    {
        W121Mtx *mp = &o->f10;
        W121Vec *row = &mp->r[1];
        c = *row;
    }
    o->f10.r[2] = dir;
    VEC_CrossProduct(&c, &dir, &a);
    o->f10.r[0] = a;
    VEC_CrossProduct(&dir, &a, &c);
    o->f10.r[1] = c;
    if (o->fa0 == 10) {
        MTX_RotZ33_(&m, data_020fe638[0], data_020fe638[1]);
        Mtx33_Mul(&m, &o->f10, &o->f10);
    }
}
#pragma thumb reset
