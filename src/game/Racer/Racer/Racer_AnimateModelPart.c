// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

typedef struct {
    u32 v;
} Unk0202b8ac_Hash;

struct Unk0202b8ac_V {
    fx32 x, y, z;
    Unk0202b8ac_V() {}
    Unk0202b8ac_V(const Unk0202b8ac_V &o) : x(o.x), y(o.y), z(o.z) {}
    Unk0202b8ac_V &operator=(const Unk0202b8ac_V &o) { x = o.x; y = o.y; z = o.z; return *this; }
};

typedef struct {
    fx32 m[9];
} Unk0202b8ac_M33;

typedef struct {
    Unk0202b8ac_M33 r;
    Unk0202b8ac_V t;
} Unk0202b8ac_M43;

typedef struct {
    u8 pad0[0x4c];
    u16 f4c;
    u16 f4e;
    Unk0202b8ac_V f50;
} Unk0202b8ac_Node2;

typedef struct {
    u8 pad0[4];
    Unk0202b8ac_V pos;          /* 0x04 */
    Unk0202b8ac_M33 rot;        /* 0x10 */
    Unk0202b8ac_V scl;          /* 0x34 */
    Unk0202b8ac_Node2 *f40;     /* 0x40 */
    u8 pad44[5];
    u8 f49;             /* 0x49 */
} Unk0202b8ac_Obj;

typedef struct {
    u8 pad0[0x18];
    s32 f18;
    u8 pad1c[4];
    Unk0202b8ac_V *f20;
    Unk0202b8ac_M43 *f24;
    u8 pad28[0x48 - 0x28];
    fx32 f48;
} Unk0202b8ac_Body;

typedef struct {
    u8 pad0[0x40];
    Unk0202b8ac_Body *f40;          /* 0x040 */
    u8 pad44[0x74c - 0x44];
    u32 h74c;               /* 0x74c */
    u32 h750;               /* 0x750 */
    u32 h754;               /* 0x754 */
    u32 h758;               /* 0x758 */
    u32 h75c;               /* 0x75c */
    u8 pad760[0x770 - 0x760];
    Unk0202b8ac_Obj *f770;          /* 0x770 */
    Unk0202b8ac_Obj *f774[2];       /* 0x774 */
    Unk0202b8ac_V f77c;             /* 0x77c */
    Unk0202b8ac_V f788;             /* 0x788 */
    u16 f794;               /* 0x794 */
    u16 f796;               /* 0x796 */
    s32 f798;               /* 0x798 */
    u8 pad79c[4];
    Unk0202b8ac_Obj *f7a0;          /* 0x7a0 */
    u16 f7a4;               /* 0x7a4 */
    u8 pad7a6[0x834 - 0x7a6];
    s32 f834;               /* 0x834 */
    u8 pad838[4];
    u8 pad83c[0x8c8 - 0x83c];
    fx32 f8c8;              /* 0x8c8 */
    u8 pad8cc[0x900 - 0x8cc];
    fx32 f900;              /* 0x900 */
} Unk0202b8ac_Kart;

typedef struct {
    u8 pad0[0x20];
    fx32 f20;
    u8 pad24[0x34 - 0x24];
    fx32 f34;
    u8 pad38[0x4c - 0x38];
    fx32 f4c;
} Unk0202b8ac_Prm;

typedef struct {
    u8 pad0[0x14];
    fx32 f14;
} Unk0202b8ac_Prm2;

extern "C" {
extern Unk0202b8ac_Prm data_02105dd0;
extern Unk0202b8ac_Prm2 data_02105d50;
extern s16 FX_SinCosTable_[];
}

extern "C" {
fx32 FX_Mul(fx32 a, fx32 b);
void Mtx33_Mul(const Unk0202b8ac_M33 *a, const Unk0202b8ac_M43 *b, Unk0202b8ac_M33 *out);
void MTX_MultVec33(const Unk0202b8ac_V *v, const void *m, Unk0202b8ac_V *out);
void Racer_AnimateModelPart(Unk0202b8ac_Kart *p, Unk0202b8ac_Hash h, const Unk0202b8ac_V *pos, s32 unused, u16 *rx, u16 *ry, u16 *rz);
}

static inline fx32 FxMul_0202b8ac(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline u16 RadToIdx_0202b8ac(fx32 r)
{
    return (u16)(((s64)r * 0x28be60db9391ULL + 0x80000000000ULL) >> 44);
}

static inline void Rot_0202b8ac(Unk0202b8ac_M33 *mm, u16 x, u16 y, u16 z)
{
    s32 *m = mm->m;
    /* negated in place before the table lookups, as in the original order */
    x = (u16)-x;
    z = (u16)-z;
    s32 cA = FX_SinCosTable_[(x >> 4) * 2 + 1];
    s32 sA = FX_SinCosTable_[(x >> 4) * 2];
    s32 cB = FX_SinCosTable_[(y >> 4) * 2 + 1];
    s32 sB = FX_SinCosTable_[(y >> 4) * 2];
    s32 cC = FX_SinCosTable_[(z >> 4) * 2 + 1];
    s32 sC = FX_SinCosTable_[(z >> 4) * 2];
    s32 t0 = (cA * sB) >> 12;
    s32 t1 = (sA * sB) >> 12;
    m[0] = (cB * cC) >> 12;
    m[1] = (-cB * sC) >> 12;
    m[2] = -sB;
    m[3] = (-t1 * cC + cA * sC) >> 12;
    m[4] = (t1 * sC + cA * cC) >> 12;
    m[5] = (-sA * cB) >> 12;
    m[6] = (t0 * cC + sA * sC) >> 12;
    m[7] = (-t0 * sC + sA * cC) >> 12;
    m[8] = (cA * cB) >> 12;
}

static inline void Scale_0202b8ac(fx32 *o, const Unk0202b8ac_V *v, fx32 s)
{
    fx32 rz = FxMul_0202b8ac(v->z, s);
    fx32 ry = FxMul_0202b8ac(v->y, s);
    fx32 rx = FxMul_0202b8ac(v->x, s);
    o[0] = rx;
    o[1] = ry;
    o[2] = rz;
}

static inline void SetScl_0202b8ac(Unk0202b8ac_Node2 *n, u16 a, u16 b, Unk0202b8ac_V v)
{
    n->f4c = a;
    n->f4e = b;
    n->f50 = *(Unk0202b8ac_V *)(fx32 *)&v; /* the cast keeps the by-value copy in memory */
}

static inline void SetS_0202b8ac(Unk0202b8ac_Obj *o, const Unk0202b8ac_V &v)
{
    o->scl.x = v.x;
    o->scl.y = v.y;
    o->scl.z = v.z;
}

static inline void Add_0202b8ac(const fx32 *a, const fx32 *b, fx32 *o)
{
    fx32 z = a[2] + b[2];
    fx32 y = a[1] + b[1];
    fx32 x = a[0] + b[0];
    o[0] = x;
    o[1] = y;
    o[2] = z;
}

static inline void MulAdd_0202b8ac(Unk0202b8ac_Kart *p, const Unk0202b8ac_V *pos, fx32 off, fx32 *o)
{
    Unk0202b8ac_M43 *mt = p->f40->f24;
    const Unk0202b8ac_V *row = (const Unk0202b8ac_V *)&mt->r.m[3];
    fx32 k = pos->y + off;
    Unk0202b8ac_V c(*row);
    c.x = FxMul_0202b8ac(c.x, k);
    c.y = FxMul_0202b8ac(c.y, k);
    c.z = FxMul_0202b8ac(c.z, k);
    Add_0202b8ac((fx32 *)p->f40->f20, (fx32 *)&c, o);
}

#pragma thumb on

void Racer_AnimateModelPart(Unk0202b8ac_Kart *p, Unk0202b8ac_Hash h, const Unk0202b8ac_V *pos, s32 unused, u16 *rx, u16 *ry, u16 *rz)
{
    Unk0202b8ac_V v;
    Unk0202b8ac_M33 m;
    Unk0202b8ac_V s;
    Unk0202b8ac_V w;
    Unk0202b8ac_V off;
    Unk0202b8ac_V r770;
    Unk0202b8ac_V r7a0;
    Unk0202b8ac_V s7a0;
    Unk0202b8ac_V u;
    Unk0202b8ac_V t;
    Unk0202b8ac_V r;
    Unk0202b8ac_V dd;
    s32 i;

    if (h.v == p->h750 || h.v == p->h74c) {
        *ry += RadToIdx_0202b8ac(FX_Mul(p->f8c8, data_02105dd0.f4c));
        *rx += RadToIdx_0202b8ac(p->f900);
    } else if (h.v == p->h754) {
        *rx += RadToIdx_0202b8ac(p->f900);
    } else if (h.v == p->h758) {
        *rz += RadToIdx_0202b8ac(p->f900);
    }
    if (h.v != p->h75c && p->f40->f18 <= 0) {
        return;
    }
    p->f798 = 2;
    if (p->f77c.x > 0x100) {
        Rot_0202b8ac(&m, *rx, *ry, *rz);
        Mtx33_Mul(&m, p->f40->f24, &m);
        MTX_MultVec33(pos, p->f40->f24, &v);
        Scale_0202b8ac((fx32 *)&s, (Unk0202b8ac_V *)&m.m[6], data_02105dd0.f34);
        for (i = 0; i < 2; i++) {
            if (p->f774[i] != 0) {
                off.x = p->f788.x;
                off.y = p->f788.y;
                off.z = p->f788.z;
                if (i > 0) {
                    off.x = -off.x;
                }
                MTX_MultVec33(&off, &m, &w);
                Add_0202b8ac((fx32 *)p->f40->f20, (fx32 *)&w, (fx32 *)&t);
                Add_0202b8ac((fx32 *)&t, (fx32 *)&v, (fx32 *)&u);
                p->f774[i]->pos = u;
                p->f774[i]->rot = m;
                if (p->f834 != 0) {
                    fx32 d = FX_Mul(p->f40->f48, data_02105dd0.f20);
                    dd.x = d;
                    dd.y = d;
                    dd.z = d;
                    Add_0202b8ac((fx32 *)&p->f77c, (fx32 *)&dd, (fx32 *)&r);
                    SetS_0202b8ac(p->f774[i], r);
                } else {
                    SetS_0202b8ac(p->f774[i], p->f77c);
                }
                SetScl_0202b8ac(p->f774[i]->f40, p->f796, p->f794, s);
            }
        }
    }
    if (p->f770->f49 != 0) {
        MulAdd_0202b8ac(p, pos, 0x5000, (fx32 *)&r770);
        p->f770->pos = r770;
        p->f770->rot = p->f40->f24->r;
    }
    if (p->f7a0->f49 != 0) {
        MulAdd_0202b8ac(p, pos, 0xf000, (fx32 *)&r7a0);
        p->f7a0->pos = r7a0;
        p->f7a0->rot = p->f40->f24->r;
        Scale_0202b8ac((fx32 *)&s7a0,(Unk0202b8ac_V *)&p->f40->f24->r.m[6], data_02105d50.f14);
        SetScl_0202b8ac(p->f7a0->f40, 0x7fff, p->f7a4, s7a0);
    }
}

#pragma thumb reset
