#ifndef W121_FX0201_H
#define W121_FX0201_H
/* Item/projectile effect object (0x0201d894 family). C++ only (virtual Start). */
#include <nitro/types.h>

struct W121Key {
    s32 v;
    W121Key() {}
    bool operator==(const W121Key &o) const { return v == o.v; }
};

static inline fx32 W121_FxMul(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

struct W121Vec {
    fx32 x, y, z;
};

typedef struct {
    W121Vec r[3];
} W121Mtx;

typedef struct {
    W121Vec pos;
    fx32 fc;
    W121Vec nrm;
    s32 f1c;
    u8 pad20[0x28 - 0x20];
} W121Hit;

typedef struct {
    u8 pad0[4];
    W121Vec f4;
    W121Mtx f10;
    u8 pad34[0x938 - 0x34];
    s32 f938;
} W121Obj50;

typedef struct {
    u8 pad0[0xc];
    struct {
        u8 pad0[4];
        s32 f4;
    } *fc;
} W121Obj58;


struct W121Item {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual W121Key GetKey();
    W121Vec f4;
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
    W121Vec f4;
    W121Mtx f10;
    W121Vec f34;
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
    W121Vec fb0;
    W121Vec fbc;
    s32 fc8;
    s32 fcc;
    s32 fd0;
    s32 fd4;
    s32 fd8;
    u8 fdc;
};

typedef struct {
    u8 pad[0x1c];
    fx32 f1c;
    fx32 f20;
    fx32 f24;
    fx32 f28;
    fx32 f2c;
    fx32 f30;
    fx32 f34;
    u8 pad38[0x48 - 0x38];
    fx32 f48;
    fx32 f4c;
    fx32 f50;
    u8 pad54[0x78 - 0x54];
    fx32 f78;
    W121Key f7c;
} W121Data;

extern "C" {
extern u8 *gTrack;
extern W121Data sProjectileTuning;
extern W121Fx **data_027e0068;
extern void *gAudioManager;
fx32 VEC_Mag(const W121Vec *v);
void VEC_Normalize(const W121Vec *a, W121Vec *b);
void VEC_CrossProduct(const W121Vec *a, const W121Vec *b, W121Vec *out);
fx32 VEC_DotProduct(const W121Vec *a, const W121Vec *b);
fx32 FX_Mul(fx32 a, fx32 b);
BOOL Track_Raycast(u8 *g, const W121Vec *a, const W121Vec *b, s32 f, W121Hit *hit, fx32 r);
void Projectile_Launch(W121Fx *fx, void *owner, s32 type, s32 a3, s32 a4, s32 a5, u8 a6, s32 a7);
void Projectile_InitModel(W121Fx *fx);
void AudioManager_PlayEffect3D(void *mgr, u32 id, W121Vec *pos);
void Projectile_UpdateDropped(W121Fx *o);
void Projectile_UpdateBullet(W121Fx *o);
void Projectile_UpdateHoming(W121Fx *o);
void Projectile_Explode(W121Fx *o, BOOL flag);
void Projectile_CheckHits(W121Fx *o, W121Vec *prev);
void Racer_SetPickup(void *, s32, s32);
void Model_UpdateAnims(void *);
}

/* Cast-pointer helpers: keep Vec temporaries on the stack. */
static inline void W121_Scale(s32 *out, const W121Vec *v, fx32 s)
{
    fx32 z = W121_FxMul(v->z, s);
    fx32 y = W121_FxMul(v->y, s);
    fx32 x = W121_FxMul(v->x, s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void W121_Add(s32 *out, const W121Vec *a, const W121Vec *b)
{
    fx32 z = a->z + b->z;
    fx32 y = a->y + b->y;
    fx32 x = a->x + b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void W121_Sub(s32 *out, const W121Vec *a, const W121Vec *b)
{
    fx32 z = a->z - b->z;
    fx32 y = a->y - b->y;
    fx32 x = a->x - b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void W121_Neg(s32 *out, const W121Vec *a)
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

#endif
