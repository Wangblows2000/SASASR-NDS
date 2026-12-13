// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

static inline fx32 FxMul_02012734(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

typedef struct { s16 v[3]; } SVec_02012734;
typedef struct { fx32 x, y, z; } Vec_02012734;
typedef struct { Vec_02012734 r[3]; } Mtx_02012734;

typedef struct {
    u64 x;
    u64 mul;
    u64 add;
} Rand_02012734;

static inline void Set_02012734(s32 *o, fx32 x, fx32 y, fx32 z)
{
    o[0] = x;
    o[1] = y;
    o[2] = z;
}

static inline void Scale_02012734(s32 *o, const Vec_02012734 *v, fx32 s)
{
    fx32 rz = FxMul_02012734(v->z, s);
    fx32 ry = FxMul_02012734(v->y, s);
    fx32 rx = FxMul_02012734(v->x, s);
    o[0] = rx;
    o[1] = ry;
    o[2] = rz;
}

static inline void ScaleS_02012734(s32 *o, const SVec_02012734 *v, fx32 s)
{
    fx32 rz = FxMul_02012734(v->v[2], s);
    fx32 ry = FxMul_02012734(v->v[1], s);
    fx32 rx = FxMul_02012734(v->v[0], s);
    o[0] = rx;
    o[1] = ry;
    o[2] = rz;
}

static inline void Add_02012734(s32 *o, const Vec_02012734 *a, const Vec_02012734 *b)
{
    fx32 rz = a->z + b->z;
    fx32 ry = a->y + b->y;
    fx32 rx = a->x + b->x;
    o[0] = rx;
    o[1] = ry;
    o[2] = rz;
}

static inline void Sub_02012734(s32 *o, const Vec_02012734 *a, const Vec_02012734 *b)
{
    fx32 rz = a->z - b->z;
    fx32 ry = a->y - b->y;
    fx32 rx = a->x - b->x;
    o[0] = rx;
    o[1] = ry;
    o[2] = rz;
}

static inline void AddTo_02012734(Vec_02012734 *v, const Vec_02012734 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

typedef struct {
    Vec_02012734 pos;
    SVec_02012734 sv;
    u8 pad12[0x20 - 0x12];
} Ent_02012734;

typedef struct { Ent_02012734 *e; } Tab_02012734;

typedef struct {
    u8 pad0[0x2658];
    Tab_02012734 *f2658;
} G70_02012734;

typedef struct {
    Vec_02012734 pos;
    u8 padc[4];
    u8 active;
    u8 pad11[3];
} Pt_02012734;

typedef struct {
    u8 pad0[0x26c];
    s32 n;
    s32 count;
    Pt_02012734 tab[1];
} G6c_02012734;

typedef struct {
    u8 pad0[0x14];
    fx32 f14;
    fx32 f18;
    fx32 f1c;
    u8 pad20[0x2c - 0x20];
    fx32 f2c;
} Prm_02012734;

typedef struct {
    u8 pad0[4];
    Vec_02012734 f4;
    Mtx_02012734 mtx;
    u8 pad34[0xb50 - 0x34];
    s32 fb50;
} Racer_02012734;

typedef struct {
    u8 pad0[0x24];
    Racer_02012734 *f24;
} Own_02012734;

typedef struct {
    u8 pad0[0x20];
    fx32 f20;
    u8 pad24[0x28 - 0x24];
} Hit_02012734;

typedef struct {
    u8 pad0[4];
    Own_02012734 *f4;
    u8 f8;
    u8 f9;
    u8 padA[2];
    s32 fc;
    s32 f10;
    fx32 f14;
    fx32 f18;
    s32 f1c;
    fx32 f20;
    fx32 f24;
} Obj_02012734;

extern "C" {
extern Rand_02012734 data_02115134;
extern G6c_02012734 *data_027e006c;
extern G70_02012734 *data_027e0070;
extern Prm_02012734 data_02103ff4;
s32 func_020339e8(G70_02012734 *g, const Pt_02012734 *p);
s32 func_02033c6c(G70_02012734 *g, s32 idx);
void func_020cdbe8(const Vec_02012734 *a, Vec_02012734 *b);
fx32 func_020cdcfc(const Vec_02012734 *a, const Vec_02012734 *b);
fx32 func_020ce1a4(fx32 a, fx32 b);
BOOL func_01ffe080(G70_02012734 *g, const Vec_02012734 *a, const Vec_02012734 *b, s32 f, Hit_02012734 *hit, fx32 r);
s32 func_02012be8(Obj_02012734 *o, s32 idx, u8 mode);
void func_02012734(Obj_02012734 *o, Vec_02012734 *outA, Vec_02012734 *pos, Vec_02012734 *outC, fx32 *outD);
}

static inline u32 Rand_02012734f(Rand_02012734 *c, u32 max)
{
    c->x = c->mul * c->x + c->add;
    if (max == 0) {
        return (u32)(c->x >> 32);
    }
    return (u32)(((c->x >> 32) * max) >> 32);
}

static inline void Normalize_02012734(Vec_02012734 *out, const Vec_02012734 *in)
{
    Vec_02012734 t;
    t = *in;
    func_020cdbe8(&t, &t);
    *out = t;
}

#pragma thumb on

void func_02012734(Obj_02012734 *o, Vec_02012734 *outA, Vec_02012734 *pos, Vec_02012734 *outC, fx32 *outD)
{
    Vec_02012734 tgt;
    Hit_02012734 hit;
    s32 cur;
    s32 k;

    if (o->f8) {
        o->f1c = -1;
        o->f20 = 0x14000;
        o->f24 = 0;
        o->f8 = 0;
    }
    if (o->f9) {
        if (--o->f10 <= 0) {
            G6c_02012734 *g;
            o->f10 = Rand_02012734f(&data_02115134, 0x78) + 0xb4;
            o->f14 = 0;
            g = data_027e006c;
            if (g->count > 1) {
                s32 i = o->f1c;
                BOOL found = FALSE;
                do {
                    i++;
                    if (i >= g->n) {
                        i = 0;
                    }
                    if (g->tab[i].active) {
                        found = TRUE;
                    }
                } while (!found);
                o->fc = func_020339e8(data_027e0070, &g->tab[i]);
                o->fc = func_02033c6c(data_027e0070, o->fc);
                o->fc = func_02033c6c(data_027e0070, o->fc);
                o->fc = func_02033c6c(data_027e0070, o->fc);
            } else {
                o->fc = 0;
            }
        }
        {
            s32 next = func_02033c6c(data_027e0070, o->fc);
            Vec_02012734 d;
            Vec_02012734 ds;
            Vec_02012734 ss;
            Vec_02012734 dir;
            *pos = data_027e0070->f2658->e[o->fc].pos;
            Sub_02012734((s32 *)&d, &data_027e0070->f2658->e[next].pos, pos);
            Normalize_02012734(&dir, &d);
            Scale_02012734((s32 *)&ds, &dir, o->f14);
            AddTo_02012734(pos, &ds);
            ScaleS_02012734((s32 *)&ss, &data_027e0070->f2658->e[o->fc].sv, data_02103ff4.f1c);
            AddTo_02012734(pos, &ss);
            o->f14 += 0x2000;
            cur = o->fc;
        }
    } else {
        Vec_02012734 es;
        Racer_02012734 *r = o->f4->f24;
        cur = r->fb50;
        *pos = r->f4;
        {
            const Mtx_02012734 *mp = &o->f4->f24->mtx;
            const Vec_02012734 *row = &mp->r[1];
            Scale_02012734((s32 *)&es, row, data_02103ff4.f18);
        }
        AddTo_02012734(pos, &es);
    }
    {
        Vec_02012734 cs;
        ScaleS_02012734((s32 *)&cs, &data_027e0070->f2658->e[cur].sv, data_02103ff4.f14);
        Add_02012734((s32 *)&tgt, &data_027e0070->f2658->e[cur].pos, &cs);
    }
    Vec_02012734 neg;
    {
        const SVec_02012734 *sv = &data_027e0070->f2658->e[cur].sv;
        Set_02012734((s32 *)&neg, -sv->v[0], -sv->v[1], -sv->v[2]);
    }
    if (func_01ffe080(data_027e0070, &tgt, &neg, 1, &hit, 0x14000)) {
        o->f18 = hit.f20;
    }
    if (cur < 0) {
        return;
    }
    k = func_02012be8(o, cur, o->f9);
    if (k < 0) {
        return;
    }
    o->f1c = k;
    *outA = data_027e006c->tab[k].pos;
    *outD = 0x17000;
    if (!o->f9) {
        *outD -= func_020ce1a4(func_020cdcfc(outA, pos), 0x52);
        if (*outD < data_02103ff4.f2c) {
            *outD = 0xa000;
        }
    }
    {
        fx32 t = func_020ce1a4(*outD - o->f20, 0xcd);
        fx32 u = func_020ce1a4(o->f24, 0xf33);
        u += t;
        o->f24 = u;
        o->f24 = func_020ce1a4(o->f24, 0x666);
        o->f20 += o->f24;
        *outD = o->f20;
    }
    Vec_02012734 up;
    Set_02012734((s32 *)&up, 0, 0x1000, 0);
    *outC = up;
}

#pragma thumb reset
