// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>
#include "base.h"

typedef struct RayHit RayHit;
typedef struct VecFx32 VecFx32;
typedef struct W121Mtx W121Mtx;
typedef struct W121Obj50 W121Obj50;
typedef struct W121Obj58 W121Obj58;

typedef s32 fx32;

struct VecFx32 {
    /* 000 */ fx32 x;
    /* 004 */ fx32 y;
    /* 008 */ fx32 z;
};

struct RayHit {
    /* 000 */ VecFx32 pos;
    /* 00c */ fx32 dist;
    /* 010 */ VecFx32 normal;
    /* 01c */ s32 surface;  /* SurfaceMask bit */
    /* 020 */ s32 section;
    /* 024 */ u16 colour;
};

struct W121Mtx {
    VecFx32 r[3];
};

struct W121Obj50 {
    u8 pad0[4];
    VecFx32 f4;
    W121Mtx f10;
    u8 pad34[0x938 - 0x34];
    s32 f938;
};

struct W121Obj58 {
    u8 pad0[0xc];
    struct {
        u8 pad0[4];
        s32 f4;
    } *fc;
};

#define sProjectileTuning data_02104a24_w121
/* Item/projectile effect object (0x0201d894 family). C++ only (virtual Start). */

struct W121Key {
    s32 v;
    W121Key() {}
    bool operator==(const W121Key &o) const { return v == o.v; }
};

static inline fx32 W121_FxMul(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

struct W121Item {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void GetTypeHash();
    W121Key GetKey() { W121Key r; ((void (*)(W121Key *, void *))(*(void ***)this)[4])(&r, this); return r; }
    VecFx32 f4;
    W121Mtx f10;
    u8 pad34[0xd8 - 0x34];
    W121Mtx fd8;
};

struct W121Fx {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void Start(s32 a);
    VecFx32 f4;
    W121Mtx f10;
    VecFx32 f34;
    void *f40;
    u8 pad44[0x49 - 0x44];
    u8 f49;
    u8 pad4a[0x50 - 0x4a];
    W121Obj50 *f50;
    struct W121Item *f54;
    W121Obj58 *f58;
    fx32 f5c;
    u8 pad60[0x84 - 0x60];
    fx32 f84;
    fx32 f88;
    fx32 f8c;
    s32 f90;
    s32 f94;
    s32 f98;
    s32 f9c;
    s32 fa0;
    u8 pada4[0xa8 - 0xa4];
    s32 fa8;
    s32 fac;
    VecFx32 fb0;
    VecFx32 fbc;
    s32 fc8;
    s32 fcc;
    s32 fd0;
    s32 fd4;
    s32 fd8;
    u8 fdc;
};

extern "C" {
extern u8 *gTrack;
extern W121Fx **data_027e0068;
extern void *gAudioManager;
fx32 VEC_Mag(const VecFx32 *v);
void VEC_Normalize(const VecFx32 *a, VecFx32 *b);
void VEC_CrossProduct(const VecFx32 *a, const VecFx32 *b, VecFx32 *out);
fx32 VEC_DotProduct(const VecFx32 *a, const VecFx32 *b);
fx32 FX_Mul(fx32 a, fx32 b);
BOOL Track_Raycast(u8 *g, const VecFx32 *a, const VecFx32 *b, s32 f, RayHit *hit, fx32 r);
void Projectile_Launch(W121Fx *fx, void *owner, s32 type, s32 a3, s32 a4, s32 a5, u8 a6, s32 a7);
void Projectile_InitModel(W121Fx *fx);
void AudioManager_PlayEffect3D(void *mgr, u32 id, VecFx32 *pos);
void Projectile_UpdateBullet(W121Fx *o);
}

/* Cast-pointer helpers: keep Vec temporaries on the stack. */
static inline void W121_Scale(s32 *out, const VecFx32 *v, fx32 s)
{
    fx32 z = W121_FxMul(v->z, s);
    fx32 y = W121_FxMul(v->y, s);
    fx32 x = W121_FxMul(v->x, s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void W121_Add(s32 *out, const VecFx32 *a, const VecFx32 *b)
{
    fx32 z = a->z + b->z;
    fx32 y = a->y + b->y;
    fx32 x = a->x + b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void W121_Sub(s32 *out, const VecFx32 *a, const VecFx32 *b)
{
    fx32 z = a->z - b->z;
    fx32 y = a->y - b->y;
    fx32 x = a->x - b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void W121_Neg(s32 *out, const VecFx32 *a)
{
    fx32 z = -a->z;
    fx32 y = -a->y;
    fx32 x = -a->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void W121_Set(s32 *out, fx32 x, fx32 y, fx32 z)
{
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void W121_Spawn(void *owner, s32 type)
{
    W121Fx *fx;
    s32 i;
    W121Fx **tab = data_027e0068;
    for (i = 0; i < 12; i++) {
        fx = tab[i];
        if (!fx->f49) {
            Projectile_Launch(fx, owner, type, 0, 0, 0, *((u8 *)owner + 0xc58), 0);
            Projectile_InitModel(fx);
            fx->Start(1);
            break;
        }
    }
}
#undef sProjectileTuning

/* const array of plain words (not W121Data, whose Key member has a constructor):
   only then does the compiler treat the tuning table as read-only and let its
   loads move above stores to address-taken locals. */
extern "C" const s32 sProjectileTuning[];

#define TUNE_F48 (sProjectileTuning[0x48 / 4])
#define TUNE_F4C (sProjectileTuning[0x4c / 4])
#define TUNE_F50 (sProjectileTuning[0x50 / 4])

#pragma thumb on

static inline void ScaleIn_0201dd44(s32 *v, fx32 s)
{
    v[0] = W121_FxMul(v[0], s);
    v[1] = W121_FxMul(v[1], s);
    v[2] = W121_FxMul(v[2], s);
}

void Projectile_UpdateBullet(W121Fx *o)
{
    VecFx32 d;
    VecFx32 prev;
    RayHit hit;
    VecFx32 n;
    VecFx32 start;
    VecFx32 dir;
    VecFx32 a;
    VecFx32 b;
    VecFx32 refl;
    VecFx32 a2;
    VecFx32 c;
    VecFx32 negn;
    VecFx32 e;
    VecFx32 addtmp;
    VecFx32 t;
    VecFx32 subtmp;
    VecFx32 negb;
    VecFx32 subtmp2;
    VecFx32 subtmp3;
    VecFx32 p;
    VecFx32 negc;
    VecFx32 d2;
    VecFx32 t2;
    fx32 s;

    {
        W121Mtx *mp = &o->f10;
        VecFx32 *row = &mp->r[2];
        W121_Scale((s32 *)&d, row, o->f84);
    }
    prev = o->f4;
    o->f4.x += d.x;
    o->f4.y += d.y;
    o->f4.z += d.z;
    {
        W121Mtx *mp = &o->f10;
        VecFx32 *row = &mp->r[1];
        n = *row;
    }
    W121_Neg((s32 *)&negn, &n);
    n = negn;
    W121_Scale((s32 *)&e, &n, TUNE_F50);
    W121_Sub((s32 *)&start, &o->f4, &e);
    if (Track_Raycast(gTrack, &start, &n, 1, &hit, 0x14000) && hit.dist < 0x14000) {
        o->f88 = 0;
        W121_Scale((s32 *)&t, &hit.normal, TUNE_F4C);
        W121_Add((s32 *)&addtmp, &hit.pos, &t);
        o->f4 = addtmp;
        W121_Sub((s32 *)&subtmp, &o->f4, &prev);
        dir = subtmp;
        VEC_Normalize(&dir, &dir);
        VEC_CrossProduct(&dir, &hit.normal, &a);
        VEC_CrossProduct(&a, &hit.normal, &b);
        o->f10.r[0] = a;
        o->f10.r[1] = hit.normal;
        W121_Neg((s32 *)&negb, &b);
        o->f10.r[2] = negb;
    } else {
        o->f88 += o->f8c;
        W121_Sub((s32 *)&subtmp2, &o->f4, &prev);
        dir = subtmp2;
        VEC_Normalize(&dir, &dir);
    }
    if (o->fcc == 0) {
        if (Track_Raycast(gTrack, &prev, &dir, 6, &hit, 0x14000)) {
            W121_Sub((s32 *)&subtmp3, &o->f4, &prev);
            if (hit.dist <= VEC_Mag(&subtmp3) + 0x3000) {
                o->f4 = hit.pos;
                if (hit.surface == 4) {
                    W121_Spawn(o, 0x22);
                    p = o->f4;
                    AudioManager_PlayEffect3D(gAudioManager, 0x52f663f9, &p);
                    o->Start(0);
                } else {
                    s = FX_Mul(0x2000, VEC_DotProduct(&dir, &hit.normal));
                    t2 = hit.normal;
                    ScaleIn_0201dd44((s32 *)&t2, s);
                    W121_Sub((s32 *)&refl, &dir, &t2);
                    VEC_Normalize(&refl, &refl);
                    {
                        W121Mtx *mp = &o->f10;
                        VecFx32 *row = &mp->r[1];
                        c = *row;
                    }
                    VEC_CrossProduct(&refl, &c, &a2);
                    VEC_CrossProduct(&refl, &a2, &c);
                    o->f10.r[0] = a2;
                    W121_Neg((s32 *)&negc, &c);
                    o->f10.r[1] = negc;
                    o->f10.r[2] = refl;
                    o->fcc = 0;
                }
            }
        }
    } else {
        o->fcc--;
    }
    if (o->f88 > TUNE_F48) {
        W121_Scale((s32 *)&d2, &n, o->f88);
        o->f4.x += d2.x;
        o->f4.y += d2.y;
        o->f4.z += d2.z;
    }
}
#pragma thumb reset
