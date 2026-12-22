// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>

static inline fx32 FxMul_02019090(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

struct Vec_02019090 {
    fx32 x, y, z;
    Vec_02019090() {}
    Vec_02019090 &operator=(const Vec_02019090 &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

struct Mtx_02019090 {
    Vec_02019090 r[3];
};

struct Node_02019090 {
    u8 pad0[4];
    u8 f4;
};

struct Racer_02019090 {
    u8 pad0[4];
    Vec_02019090 pos;
    u8 pad10[0xacc - 0x10];
    u8 facc;
};

struct Game_02019090 {
    u8 pad0[0x774];
    s32 n;
};

struct Param_02019090 {
    fx32 f0;
    fx32 f4;
};

struct Obj_02019090 {
    virtual void v0();
    Vec_02019090 pos;     /* 0x04 */
    Mtx_02019090 m;       /* 0x10 */
    Vec_02019090 scale;   /* 0x34 */
    Node_02019090 *f40;
    u8 pad44[0x4c - 0x44];
    Node_02019090 *f4c;
    Mtx_02019090 m2;      /* 0x50 */
    Vec_02019090 prev;    /* 0x74 */
    s32 f80;
    s32 f84;
    u16 f88;
    u8 f8a;
};

extern "C" {
extern s16 data_020fe5b8[];
extern Param_02019090 data_021047ac;
extern Game_02019090 *data_027e006c;
extern Racer_02019090 *data_027e0074[];
extern Vec_02019090 data_02107b54;
void func_02019350(Obj_02019090 *o, Racer_02019090 *r);
void func_02019090(Obj_02019090 *o);
}

#pragma thumb on

static inline void Scale_02019090(s32 *out, const Vec_02019090 *v, fx32 s)
{
    fx32 z = FxMul_02019090(v->z, s);
    fx32 y = FxMul_02019090(v->y, s);
    fx32 x = FxMul_02019090(v->x, s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Add_02019090(s32 *out, const Vec_02019090 *a, const Vec_02019090 *b)
{
    fx32 z = a->z + b->z;
    fx32 y = a->y + b->y;
    fx32 x = a->x + b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline const Vec_02019090 *Row_02019090(const Mtx_02019090 *m, s32 i)
{
    return &m->r[i];
}

static inline fx32 Abs_02019090(fx32 a)
{
    return a < 0 ? -a : a;
}

#define MAX_02019090(a, b) ((a) >= (b) ? (a) : (b))

void func_02019090(Obj_02019090 *o)
{
    Vec_02019090 sum;
    Vec_02019090 b;
    Vec_02019090 a;
    Vec_02019090 sc;

    if (o->f84 == 0) {
        fx32 s;
        s32 i;
        s32 n;

        o->f88 += 0x29a;
        s = data_020fe5b8[(o->f88 >> 4) * 2] + 0x1000;
        Scale_02019090((s32 *)&a, Row_02019090(&o->m2, 1), data_021047ac.f4);
        Scale_02019090((s32 *)&b, &a, s);
        Add_02019090((s32 *)&sum, &o->prev, &b);
        o->pos = sum;
        if (o->f40->f4 == 0) {
            return;
        }
        n = data_027e006c->n;
        for (i = 0; i < n; i++) {
            Racer_02019090 *e = data_027e0074[i];
            if (e->facc == 0) {
                fx32 dx = Abs_02019090(o->prev.x - e->pos.x);
                fx32 dy = Abs_02019090(o->prev.y - e->pos.y);
                fx32 dz = Abs_02019090(o->prev.z - e->pos.z);
                if (MAX_02019090(dx, MAX_02019090(dy, dz)) < 0x28000) {
                    func_02019350(o, e);
                    o->f4c->f4 = 0;
                    o->f84 = 0x3c;
                    return;
                }
            }
        }
        return;
    }
    if (o->f8a != 0) {
        if (--o->f84 == 0) {
            o->f40->f4 = 1;
            o->f4c->f4 = 1;
            o->f84 = 0;
            return;
        }
        if (o->f84 < 0x1e) {
            o->scale = data_02107b54;
            o->f40->f4 = (o->f84 & 4) ? 1 : 0;
            o->f4c->f4 = (o->f84 & 4) ? 1 : 0;
            return;
        }
        if (o->f84 > 0x32) {
            const Vec_02019090 &v = o->scale;
            Scale_02019090((s32 *)&sc, &v, data_021047ac.f0);
            o->scale = sc;
            return;
        }
        o->f40->f4 = 0;
        return;
    }
    o->f40->f4 = 0;
}

#pragma thumb reset
