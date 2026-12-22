// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Vec_0202bed8 {
    fx32 x, y, z;
};

struct Mtx_0202bed8 {
    Vec_0202bed8 r[3];
};

struct Node_0202bed8 {
    s16 pos[3];
    s8 dx, dz;
};

struct Flag_0202bed8 {
    u8 pad0[4];
    u8 f4;
};

struct Cam_0202bed8 {
    u8 pad0[4];
    Vec_0202bed8 pos;          /* 0x004 */
    Mtx_0202bed8 mtx;          /* 0x010 */
    u8 pad34[0xa98 - 0x34];
    s32 fa98;                  /* 0xa98 */
    u8 pada9c[0xacc - 0xa9c];
    u8 facc;                   /* 0xacc */
    u8 padacd[0xbdc - 0xacd];
    Flag_0202bed8 *fbdc[2];    /* 0xbdc */
    Node_0202bed8 *fbe4;       /* 0xbe4 */
    s32 fbe8;                  /* 0xbe8 */
    Node_0202bed8 *fbec;       /* 0xbec */
    s32 fbf0;                  /* 0xbf0 */
    Vec_0202bed8 fbf4;         /* 0xbf4 */
    Mtx_0202bed8 fc00;         /* 0xc00 */
    u8 fc24;                   /* 0xc24 */
    u8 fc25;                   /* 0xc25 */
    u8 padc26[2];
    u8 *fc28[2];               /* 0xc28 */
    u8 padc30[0xc3c - 0xc30];
    u8 fc3c;                   /* 0xc3c */
    u8 padc3d[3];
    Vec_0202bed8 fc40;         /* 0xc40 */
};

struct Tri_0202bed8 {
    Vec_0202bed8 pos;
    s16 n[3];
    u8 pad12[0x20 - 0x12];
};

struct TriTbl_0202bed8 {
    Tri_0202bed8 *tris;
};

struct World_0202bed8 {
    u8 pad0[0x2658];
    TriTbl_0202bed8 *f2658;
};

struct Cfg1_0202bed8 {
    u8 pad0[0x20];
    fx32 f20;
    u8 pad24[0x68 - 0x24];
    fx32 f68;
};

struct Cfg2_0202bed8 {
    u8 pad0[0x34];
    fx32 f34;
};

extern "C" {
extern void *data_027e006c;
extern World_0202bed8 *data_027e0070;
extern Cfg1_0202bed8 data_02105d50;
extern Cfg2_0202bed8 data_02105ed0;

s32 func_0203036c(void *p);
fx32 func_020cd8e8(fx32 a, fx32 b);
fx32 func_020ce1a4(fx32 a, fx32 b);
fx32 func_020cd920(fx32 a);
void func_020cdbe8(const Vec_0202bed8 *in, Vec_0202bed8 *out);
void func_020cdb08(const Vec_0202bed8 *a, const Vec_0202bed8 *b, Vec_0202bed8 *out);
s32 func_020339e8(World_0202bed8 *w, Vec_0202bed8 *p);
void func_0202bed8(Cam_0202bed8 *p);
}

static inline fx32 FxMul_0202bed8(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline void SetV_0202bed8(s32 *v, s32 x, s32 y, s32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void FromS16_0202bed8(s32 *v, const s16 *s)
{
    v[0] = s[0];
    v[1] = s[1];
    v[2] = s[2];
}

static inline void FromS32_0202bed8(s32 *v, const s32 *s)
{
    v[0] = s[0];
    v[1] = s[1];
    v[2] = s[2];
}

static inline void Scale_0202bed8(s32 *out, const Vec_0202bed8 *v, fx32 s)
{
    fx32 z = FxMul_0202bed8(v->z, s);
    fx32 y = FxMul_0202bed8(v->y, s);
    fx32 x = FxMul_0202bed8(v->x, s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Add_0202bed8(s32 *out, const Vec_0202bed8 *a, const Vec_0202bed8 *b)
{
    fx32 z = a->z + b->z;
    fx32 y = a->y + b->y;
    fx32 x = a->x + b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void NodePos_0202bed8(s32 *o, const Node_0202bed8 *n)
{
    SetV_0202bed8(o, n->pos[0] << 12, n->pos[1] << 12, n->pos[2] << 12);
}

static inline void NodeDir_0202bed8(Vec_0202bed8 *o, const Node_0202bed8 *n)
{
    SetV_0202bed8((s32 *)o, (n->dx << 6) + 0x1f, 0, (n->dz << 6) + 0x1f);
    o->y = func_020cd920(-func_020ce1a4(o->x, o->x) - func_020ce1a4(o->z, o->z));
}

static inline fx32 Sum_0202bed8(fx32 a, fx32 b, fx32 d, fx32 e)
{
    a += b;
    a += d;
    a += e;
    return a;
}

/* Cubic through p1..p2 (p0/p3 are the outer control points), t in [0, 1). */
static inline void Spline_0202bed8(Vec_0202bed8 *o, const Vec_0202bed8 *p0, const Vec_0202bed8 *p1, const Vec_0202bed8 *p2, const Vec_0202bed8 *p3, fx32 t)
{
    fx32 sq = func_020ce1a4(t, t);
    fx32 h = func_020ce1a4(func_020ce1a4(t, 0x800), 0x1000 - t);
    fx32 c = func_020ce1a4(t, h);
    fx32 k = func_020ce1a4(c, 0x3000);
    k += sq;
    sq = k;
    k = data_02105d50.f20 - sq; /* reusing k (not a new local) fixes its stack slot */
    o->x = Sum_0202bed8(func_020ce1a4(c - h, p0->x), func_020ce1a4(k, p1->x), func_020ce1a4(sq + h, p2->x), func_020ce1a4(-c, p3->x));
    o->y = Sum_0202bed8(func_020ce1a4(c - h, p0->y), func_020ce1a4(k, p1->y), func_020ce1a4(sq + h, p2->y), func_020ce1a4(-c, p3->y));
    o->z = Sum_0202bed8(func_020ce1a4(c - h, p0->z), func_020ce1a4(k, p1->z), func_020ce1a4(sq + h, p2->z), func_020ce1a4(-c, p3->z));
}

static inline void Ortho_0202bed8(Mtx_0202bed8 *m, Vec_0202bed8 *a, Vec_0202bed8 *b, Vec_0202bed8 *t1, Vec_0202bed8 *t2)
{
    FromS32_0202bed8((s32 *)t1, (s32 *)(Vec_0202bed8 *)((u32)&m->r[1]));
    func_020cdbe8(t1, t1);
    FromS32_0202bed8((s32 *)a, (s32 *)t1);
    FromS32_0202bed8((s32 *)t2, (s32 *)(Vec_0202bed8 *)((u32)&m->r[2]));
    func_020cdbe8(t2, t2);
    FromS32_0202bed8((s32 *)b, (s32 *)t2);
    func_020cdb08(a, b, &m->r[0]);
    func_020cdbe8(&m->r[0], &m->r[0]);
    func_020cdb08(&m->r[0], a, &m->r[2]);
    func_020cdbe8(&m->r[2], &m->r[2]);
    m->r[1].x = a->x;
    m->r[1].y = a->y;
    m->r[1].z = a->z;
}

static inline void Cpy_0202bed8(Vec_0202bed8 *d, const Vec_0202bed8 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

#pragma thumb on

void func_0202bed8(Cam_0202bed8 *p)
{
    Vec_0202bed8 pos;
    Vec_0202bed8 up;
    Vec_0202bed8 nrm;
    Vec_0202bed8 side;
    Vec_0202bed8 p0, p1, p2, p3;
    Vec_0202bed8 s1, d1, s2, d2;
    Vec_0202bed8 tmp;
    Vec_0202bed8 add;
    Vec_0202bed8 v;
    Vec_0202bed8 t2, t1, b, a;
    s32 i;

    if (func_0203036c(data_027e006c) != 0 || p->fbdc[0] == 0) {
        return;
    }
    if (p->fc24 != 0 && (p->fa98 & 0x1f) == 0) {
        if (p->fbe8 == 0x1f3) {
            p->fc24 = 0;
        }
        {
            Mtx_0202bed8 *m = &p->mtx;
            FromS32_0202bed8((s32 *)&v, (s32 *)(Vec_0202bed8 *)((u32)&m->r[2]));
        }
        func_020cdbe8(&v, &v);
        {
            fx32 vx = v.x;
            fx32 vz = v.z;
            Node_0202bed8 *r = &p->fbe4[p->fbe8];
            r->pos[0] = p->pos.x >> 12;
            r->pos[1] = p->pos.y >> 12;
            r->pos[2] = p->pos.z >> 12;
            r = &p->fbe4[p->fbe8];
            r->dx = vx >> 6;
            r->dz = vz >> 6;
        }
        p->fbe8++;
    }
    if (p->fc25 != 0) {
        fx32 t = func_020cd8e8(p->fa98 << 12, 0x20000);
        s32 i1 = t >> 12;
        s32 i2 = i1 + 1;
        s32 i3 = i2 + 1;
        s32 i0 = i1 - 1;
        s32 n = p->fbf0;
        if (i3 < n && p->facc == 0) {
            fx32 frac;
            s32 idx;
            if (i1 >= n) {
                i1 = n - 1;
            }
            if (i2 >= n) {
                i2 = n - 1;
            }
            if (i0 >= n) {
                i0 = n - 1;
            }
            if (i0 < 0) {
                i0 = 0;
            }
            frac = t & 0xfff;
            NodePos_0202bed8((s32 *)&p3, &p->fbec[i3]);
            NodePos_0202bed8((s32 *)&p2, &p->fbec[i2]);
            NodePos_0202bed8((s32 *)&p1, &p->fbec[i1]);
            NodePos_0202bed8((s32 *)&p0, &p->fbec[i0]);
            Spline_0202bed8(&pos, &p0, &p1, &p2, &p3, frac);

            NodeDir_0202bed8(&d2, &p->fbec[i2]);
            Scale_0202bed8((s32 *)&s2, &d2, frac);
            NodeDir_0202bed8(&d1, &p->fbec[i1]);
            Scale_0202bed8((s32 *)&s1, &d1, (int)0x1000 - (int)frac); /* int, not s32: keeps it from sharing Spline's 1 - t */
            Add_0202bed8((s32 *)&up, &s1, &s2);
            func_020cdbe8(&up, &up);

            idx = func_020339e8(data_027e0070, &pos);
            if (idx >= 0) {
                FromS16_0202bed8((s32 *)&tmp, data_027e0070->f2658->tris[idx].n);
                Cpy_0202bed8(&nrm, &tmp);
            } else {
                SetV_0202bed8((s32 *)&nrm, 0, 0x1000, 0);
            }
            p->fc40.x = FxMul_0202bed8(p->fc40.x, data_02105d50.f68);
            p->fc40.y = FxMul_0202bed8(p->fc40.y, data_02105d50.f68);
            p->fc40.z = FxMul_0202bed8(p->fc40.z, data_02105d50.f68);
            Scale_0202bed8((s32 *)&add, &nrm, data_02105ed0.f34);
            p->fc40.x += add.x;
            p->fc40.y += add.y;
            p->fc40.z += add.z;
            func_020cdb08(&up, &p->fc40, &side);
            Cpy_0202bed8(&p->fc00.r[0], &side);
            Cpy_0202bed8(&p->fc00.r[1], &p->fc40);
            Cpy_0202bed8(&p->fc00.r[2], &up);
            Ortho_0202bed8(&p->fc00, &a, &b, &t1, &t2);
            Cpy_0202bed8(&p->fbf4, &pos);
            p->fbdc[0]->f4 = p->fbdc[0]->f4 == 0;
        } else {
            p->fbdc[0]->f4 = 0;
            p->fc25 = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        s32 j = i;
        if (p->fc3c) {
            j = 1 - i;
        }
        *p->fc28[i] = p->fbdc[j]->f4;
    }
}

#pragma thumb reset
