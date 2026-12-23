// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>

static inline fx32 FxMul_0201d894(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

struct Vec_0201d894 {
    fx32 x, y, z;
    Vec_0201d894() {}
    Vec_0201d894(fx32 ax, fx32 ay, fx32 az) : x(ax), y(ay), z(az) {}
    Vec_0201d894 operator*(fx32 s) const
    {
        return Vec_0201d894(FxMul_0201d894(x, s), FxMul_0201d894(y, s), FxMul_0201d894(z, s));
    }
};

typedef struct {
    Vec_0201d894 r[3];
} Mtx_0201d894;

typedef struct {
    u8 pad0[0xc];
    fx32 fc;
    u8 pad10[0x28 - 0x10];
} Hit_0201d894;

typedef struct {
    u8 pad0[4];
    Vec_0201d894 f4;
    Mtx_0201d894 f10;
    u8 pad34[0x938 - 0x34];
    s32 f938;
} Obj50_0201d894;

typedef struct {
    u8 pad0[0xc];
    struct {
        u8 pad0[4];
        s32 f4;
    } *fc;
} Obj58_0201d894;

struct Fx_0201d894 {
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
    Vec_0201d894 f4;
    Mtx_0201d894 f10;
    Vec_0201d894 f34;
    void *f40;
    u8 pad44[0x50 - 0x44];
    Obj50_0201d894 *f50;
    u8 pad54[0x58 - 0x54];
    Obj58_0201d894 *f58;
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
    u8 pada4[0xb0 - 0xa4];
    Vec_0201d894 fb0;
    Vec_0201d894 fbc;
    u8 padc8[0xd0 - 0xc8];
    s32 fd0;
    s32 fd4;
};

typedef struct {
    u8 pad[0x1c];
    fx32 f1c;
    fx32 f20;
    fx32 f24;
    fx32 f28;
} Data_0201d894;

extern "C" {
extern u8 *gTrack;
extern Data_0201d894 sProjectileTuning;
fx32 VEC_Mag(const Vec_0201d894 *v);
void VEC_Normalize(const Vec_0201d894 *a, Vec_0201d894 *b);
BOOL Track_Raycast(u8 *g, const Vec_0201d894 *a, const Vec_0201d894 *b, s32 f, Hit_0201d894 *hit, fx32 r);
void Projectile_UpdateDropped(Fx_0201d894 *o);
void Projectile_UpdateBullet(Fx_0201d894 *o);
void Projectile_UpdateHoming(Fx_0201d894 *o);
void Projectile_Explode(Fx_0201d894 *o, BOOL flag);
void Projectile_CheckHits(Fx_0201d894 *o, Vec_0201d894 *prev);
void Racer_SetPickup(void *, s32, s32);
void Model_UpdateAnims(void *);
void Projectile_Update(Fx_0201d894 *o);
}

#pragma thumb on

static inline void Scale_0201d894(s32 *out, const Vec_0201d894 *v, fx32 s)
{
    fx32 z = FxMul_0201d894(v->z, s);
    fx32 y = FxMul_0201d894(v->y, s);
    fx32 x = FxMul_0201d894(v->x, s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Add_0201d894(s32 *out, const Vec_0201d894 *a, const Vec_0201d894 *b)
{
    fx32 z = a->z + b->z;
    fx32 y = a->y + b->y;
    fx32 x = a->x + b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Set_0201d894(s32 *out, fx32 x, fx32 y, fx32 z)
{
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

void Projectile_Update(Fx_0201d894 *o)
{
    Vec_0201d894 prev;
    Vec_0201d894 c0a;
    Vec_0201d894 c0b;
    Vec_0201d894 c5a;
    Vec_0201d894 c5b;
    Vec_0201d894 v;
    Vec_0201d894 s;
    Vec_0201d894 d2;
    Hit_0201d894 hit;
    Vec_0201d894 d1;
    Vec_0201d894 dir;
    Vec_0201d894 n;
    fx32 len;
    prev = o->f4;
    switch (o->f90) {
    case 1:
        Projectile_UpdateDropped(o);
        break;
    case 2:
        Scale_0201d894((s32 *)&d1, &o->fbc, o->f84);
        v = d1;
        o->f88 += o->f8c;
        Scale_0201d894((s32 *)&d2, &o->fb0, -o->f88);
        v.x += d2.x;
        v.y += d2.y;
        v.z += d2.z;
        Set_0201d894((s32 *)&s, v.x, v.y, v.z);
        len = VEC_Mag(&v);
        n = s;
        VEC_Normalize(&n, &n);
        dir = n;
        if (Track_Raycast(gTrack, &o->f4, &dir, 1, &hit, len) && hit.fc <= len) {
            Projectile_Explode(o, 1);
            o->Start(0);
        }
        o->f4.x += v.x;
        o->f4.y += v.y;
        o->f4.z += v.z;
        break;
    case 3:
        Projectile_UpdateBullet(o);
        break;
    case 4:
        Projectile_UpdateHoming(o);
        break;
    case 5: {
        Vec_0201d894 d;
        o->f4 = o->f50->f4;
        o->f10 = o->f50->f10;
        o->f94 = 0x63;
        if (o->fa0 == 4) {
            Mtx_0201d894 *mp = &o->f10;
            Vec_0201d894 *row = &mp->r[1];
            Scale_0201d894((s32 *)&c5a, row, sProjectileTuning.f28);
            d = c5a;
        } else {
            Mtx_0201d894 *mp = &o->f10;
            Vec_0201d894 *row = &mp->r[1];
            Scale_0201d894((s32 *)&c5b, row, sProjectileTuning.f24);
            d = c5b;
        }
        o->f4.x += d.x;
        o->f4.y += d.y;
        o->f4.z += d.z;
        if (o->f98 == 10) {
            Projectile_Explode(o, 0);
        }
        break;
    }
    case 0: {
        Vec_0201d894 *q = &o->f34;
        Vec_0201d894 t = *q;
        if (o->f98 > 15) {
            Set_0201d894((s32 *)&c0a, FxMul_0201d894(t.x, sProjectileTuning.f20), FxMul_0201d894(t.y, sProjectileTuning.f20), FxMul_0201d894(t.z, sProjectileTuning.f20));
            o->f34 = c0a;
        } else {
            Set_0201d894((s32 *)&c0b, FxMul_0201d894(t.x, sProjectileTuning.f1c), FxMul_0201d894(t.y, sProjectileTuning.f1c), FxMul_0201d894(t.z, sProjectileTuning.f1c));
            o->f34 = c0b;
        }
        break;
    }
    }
    if (o->f94 > 0) {
        o->f94--;
    }
    if (o->f98 > 0) {
        o->f98--;
        Projectile_CheckHits(o, &prev);
    } else {
        if (o->fa0 == 9 && o->f50->f938 == 0x13) {
            Racer_SetPickup(o->f50, 0, 1);
        }
        o->Start(0);
    }
    if (o->fd4 > 0) {
        o->fd4--;
    } else if (o->fd0 >= 0) {
        s32 m;
        s32 t = *(volatile s32 *)&o->fd0 + 0x1000;
        o->fd0 = t;
        m = o->f58->fc->f4 << 12;
        if (t > m) {
            t = m;
        }
        o->fd0 = t;
        o->f5c = t;
    }
    Model_UpdateAnims(o->f40);
}
#pragma thumb reset
