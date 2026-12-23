// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>

static inline fx32 FxMul_0201d110(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

struct Vec_0201d110 {
    fx32 x, y, z;
    Vec_0201d110() {}
    Vec_0201d110(fx32 ax, fx32 ay, fx32 az) : x(ax), y(ay), z(az) {}
    Vec_0201d110 operator*(fx32 s) const
    {
        return Vec_0201d110(FxMul_0201d110(x, s), FxMul_0201d110(y, s), FxMul_0201d110(z, s));
    }
    Vec_0201d110 &operator+=(const Vec_0201d110 &o)
    {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
    Vec_0201d110 &operator-=(const Vec_0201d110 &o)
    {
        x -= o.x;
        y -= o.y;
        z -= o.z;
        return *this;
    }
};

typedef struct {
    Vec_0201d110 r[3];
} Mtx_0201d110;

struct Key_0201d110 {
    s32 v;
    Key_0201d110() {}
    bool operator==(const Key_0201d110 &o) const { return v == o.v; }
};

typedef struct {
    u8 pad0[0x94];
    s32 f94;
} Sub_0201d110;

struct Owner_0201d110 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual Key_0201d110 GetKey();
    Vec_0201d110 f4;
    Mtx_0201d110 f10;
    u8 pad34[0xd8 - 0x34];
    Mtx_0201d110 fd8;
    u8 padfc[0x76c - 0xfc];
    Sub_0201d110 *f76c;
    u8 pad770[0x83c - 0x770];
    s32 f83c;
    u8 pad840[0x85a - 0x840];
    u8 f85a;
    u8 pad85b[0xa60 - 0x85b];
    Vec_0201d110 fa60;
};

typedef struct {
    u8 pad[0x1ac];
    u16 f1ac;
} Model_0201d110;

typedef struct {
    u8 pad0[4];
    Vec_0201d110 f4;
    Mtx_0201d110 f10;
    u8 pad34[0x50 - 0x34];
    Owner_0201d110 *f50;
    s32 f54;
    u8 pad58[0x6c - 0x58];
    Model_0201d110 *f6c;
    u8 pad70[0x90 - 0x70];
    s32 f90;
    u8 pad94[0x98 - 0x94];
    s32 f98;
    u8 pad9c[0xa0 - 0x9c];
    s32 fa0;
    s32 fa4;
    s32 fa8;
    u8 padac[0xbc - 0xac];
    Vec_0201d110 fbc;
    u8 fc8;
    u8 padc9[0xd4 - 0xc9];
    s32 fd4;
    u8 pad_d8[0xdc - 0xd8];
    u8 fdc;
    u8 fdd;
    u8 fde;
} Fx_0201d110;

typedef struct {
    s32 type;
    u8 pad4[0x10 - 4];
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    s32 f20;
    u8 pad24[0x28 - 0x24];
} Entry_0201d110;

typedef struct {
    u8 pad[0x54];
    fx32 f54;
    fx32 f58;
    fx32 f5c;
    fx32 f60;
    fx32 f64;
    fx32 f68;
    fx32 f6c;
    fx32 f70;
    fx32 f74;
    u8 pad78[0x7c - 0x78];
    Key_0201d110 f7c;
} Data_0201d110;

extern "C" {
extern Entry_0201d110 sProjectileTypes[];
extern Data_0201d110 sProjectileTuning;
extern s16 FX_SinCosTable_[];
void VEC_Normalize(const Vec_0201d110 *a, Vec_0201d110 *b);
void VEC_CrossProduct(const Vec_0201d110 *a, const Vec_0201d110 *b, Vec_0201d110 *out);
void MTX_Identity33_(Mtx_0201d110 *m);
void MTX_RotY33_(Mtx_0201d110 *m, s32 s, s32 c);
void MTX_RotX33_(Mtx_0201d110 *m, s32 s, s32 c);
void Mtx33_Mul(const Mtx_0201d110 *a, const Mtx_0201d110 *b, Mtx_0201d110 *ab);
void Projectile_InitMotion(Fx_0201d110 *o);
void Projectile_Launch(Fx_0201d110 *o, Owner_0201d110 *owner, s32 type, s32 angle, s32 a4, u8 a5, u8 a6, const Vec_0201d110 *a7);
}

#pragma thumb on

static inline Entry_0201d110 *Find_0201d110(s32 type)
{
    int i;
    for (i = 0; i < 0x15; i++) {
        if (type == sProjectileTypes[(u32)i].type)
            return &sProjectileTypes[i];
    }
    return 0;
}

static inline void Scale_0201d110(s32 *out, const Vec_0201d110 *v, fx32 s)
{
    fx32 z = FxMul_0201d110(v->z, s);
    fx32 y = FxMul_0201d110(v->y, s);
    fx32 x = FxMul_0201d110(v->x, s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void VAdd_0201d110(Vec_0201d110 *a, const Vec_0201d110 *b)
{
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

static inline void VSub_0201d110(Vec_0201d110 *a, const Vec_0201d110 *b)
{
    a->x -= b->x;
    a->y -= b->y;
    a->z -= b->z;
}

void Projectile_Launch(Fx_0201d110 *o, Owner_0201d110 *owner, s32 type, s32 angle, s32 a4, u8 a5, u8 a6, const Vec_0201d110 *a7)
{
    Mtx_0201d110 m;
    Vec_0201d110 fwd;
    Vec_0201d110 up;
    Vec_0201d110 side;
    Vec_0201d110 pos;
    Mtx_0201d110 id;
    Mtx_0201d110 r;
    Mtx_0201d110 t;
    Mtx_0201d110 r2;
    Vec_0201d110 d1;
    Vec_0201d110 d2;
    Vec_0201d110 d3;
    Vec_0201d110 d4;
    Vec_0201d110 d5;
    Vec_0201d110 d6;
    Vec_0201d110 d7;
    Vec_0201d110 d8;
    Vec_0201d110 d9;
    Entry_0201d110 *e;
    u16 color;

    e = Find_0201d110(type);
    o->fa0 = type;
    o->f50 = owner;
    o->f54 = a4;
    o->fc8 = a5;
    o->f98 = e->f14;
    o->fa4 = e->f1c;
    o->fa8 = e->f20;
    o->f90 = e->f10;
    o->fd4 = e->f18;
    angle = (u16)angle;
    o->fdc = (angle > 0x4000 && angle < 0xc000) ? 1 : 0;
    if (o->fdc && o->f90 != 2)
        o->f98 /= 2;

    color = 0x3def;
    if (o->f50->GetKey() == sProjectileTuning.f7c) {
        Owner_0201d110 *k = o->f50;
        if (type == 2 || type == 6 || type == 8 || type == 0xc || type == 0xe) {
            o->fdd = 1;
            o->fde = 0;
        } else {
            o->fdd = 0;
        }
        m = k->fd8;
        if (k->f85a) {
            {
                const Vec_0201d110 *pv = &k->fa60;
                fwd = *pv;
            }
            VEC_Normalize(&fwd, &fwd);
            up = m.r[1];
            VEC_CrossProduct(&fwd, &up, &side);
            m.r[0] = side;
            m.r[2] = fwd;
        }
        switch (k->f83c) {
        case 14: color = 0x3e0; break;
        case 10: color = 0x3c1f; break;
        case 9: color = 0x7c0f; break;
        case 8: color = 0x1f; break;
        case 2: color = 0x1ff; break;
        case 6: color = 0; break;
        case 0: color = 0x7c00; break;
        case 1: color = 0x3ff; break;
        case 4: color = 0x1f; break;
        case 19: color = 0x3e0; break;
        case 13: color = 0x7fff; break;
        case 3: color = 0x3def; break;
        case 18: color = 0x3ff; break;
        case 15: color = 0x3ff; break;
        case 16: color = 0x3e0; break;
        case 7: color = 0x1f; break;
        case 11: color = 0x3ff; break;
        case 5: color = 0x3ff; break;
        case 12: color = 0x7fff; break;
        case 17: color = 0x1f; break;
        }
    } else {
        m = o->f50->f10;
    }
    o->f6c->f1ac = color;

    {
        const Vec_0201d110 *src = a7;
        if (src == 0)
            src = &o->f50->f4;
        *(Vec_0201d110 *)&pos = *src;
    }
    if (o->f90 == 0) {
        o->f4 = pos;
        MTX_Identity33_(&id);
        o->f10 = id;
    } else {
        if (o->f90 == 1) {
            Scale_0201d110((s32 *)&d1, &m.r[2], sProjectileTuning.f74);
            pos.x -= d1.x;
            pos.y -= d1.y;
            pos.z -= d1.z;
        } else {
            Scale_0201d110((s32 *)&d2, &m.r[1], sProjectileTuning.f70);
            pos.x += d2.x;
            pos.y += d2.y;
            pos.z += d2.z;
            if (o->fdc) {
                Scale_0201d110((s32 *)&d3, &m.r[2], sProjectileTuning.f6c);
                pos.x -= d3.x;
                pos.y -= d3.y;
                pos.z -= d3.z;
            } else {
                Scale_0201d110((s32 *)&d4, &m.r[2], sProjectileTuning.f68);
                pos.x += d4.x;
                pos.y += d4.y;
                pos.z += d4.z;
            }
        }
        if (o->fa0 == 0x1f) {
            Scale_0201d110((s32 *)&d5, &m.r[2], sProjectileTuning.f64);
            pos.x += d5.x;
            pos.y += d5.y;
            pos.z += d5.z;
        }
        if (o->fa0 == 0x19) {
            Sub_0201d110 *q;
            Scale_0201d110((s32 *)&d6, &m.r[1], sProjectileTuning.f60);
            pos.x += d6.x;
            pos.y += d6.y;
            pos.z += d6.z;
            Scale_0201d110((s32 *)&d7, &m.r[2], sProjectileTuning.f5c);
            pos.x += d7.x;
            pos.y += d7.y;
            pos.z += d7.z;
            q = o->f50->f76c;
            if (q) {
                if (q->f94 == 3) {
                    Scale_0201d110((s32 *)&d8, &m.r[0], sProjectileTuning.f58);
                    pos.x += d8.x;
                    pos.y += d8.y;
                    pos.z += d8.z;
                } else {
                    Scale_0201d110((s32 *)&d9, &m.r[0], sProjectileTuning.f54);
                    pos.x += d9.x;
                    pos.y += d9.y;
                    pos.z += d9.z;
                }
            }
        }
        o->f4 = pos;
        o->f10 = m;
    }

    if (o->f90 == 2) {
        s32 a;
        MTX_RotY33_(&r, FX_SinCosTable_[(angle >> 4) << 1], FX_SinCosTable_[(u32)(((angle >> 4) << 1) + 1)]);
        Mtx33_Mul(&r, &m, &t);
        a = 0xf000;
        if (o->fa0 == 0x1f)
            a = 0xf400;
        MTX_RotX33_(&r, FX_SinCosTable_[(a >> 4) << 1], FX_SinCosTable_[(u32)(((a >> 4) << 1) + 1)]);
        Mtx33_Mul(&r, &t, &r);
        o->f10 = r;
    } else if (angle != 0) {
        MTX_RotY33_(&r2, FX_SinCosTable_[(angle >> 4) << 1], FX_SinCosTable_[(u32)(((angle >> 4) << 1) + 1)]);
        Mtx33_Mul(&r2, &m, &r2);
        o->f10 = r2;
    }
    {
        Mtx_0201d110 *mp = &o->f10;
        Vec_0201d110 *row = &mp->r[2];
        o->fbc = *row;
    }
    Projectile_InitMotion(o);
}

#pragma thumb reset
