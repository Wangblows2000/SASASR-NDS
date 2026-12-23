// cc: dsi/1.2
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

/* The casts in the constructor keep the vector temporaries in memory. */
typedef struct { s16 x, y, z; } VecS_01ffb00c;
struct Vec_01ffb00c {
    fx32 x, y, z;
    Vec_01ffb00c() {}
    Vec_01ffb00c(fx32 ax, fx32 ay, fx32 az)
    {
        ((fx32 *)this)[0] = ax;
        ((fx32 *)this)[1] = ay;
        ((fx32 *)this)[2] = az;
    }
    Vec_01ffb00c(const VecS_01ffb00c &o) : x(o.x), y(o.y), z(o.z) {}
    Vec_01ffb00c(const Vec_01ffb00c &o)
    {
        ((fx32 *)this)[0] = o.x;
        ((fx32 *)this)[1] = o.y;
        ((fx32 *)this)[2] = o.z;
    }
    Vec_01ffb00c &operator=(const Vec_01ffb00c &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

struct Fx_01ffb00c {
    fx32 v;
    Fx_01ffb00c() {}
    Fx_01ffb00c(fx32 a) : v(a) {}
    Fx_01ffb00c(const Fx_01ffb00c &o) : v(o.v) {}
};

typedef struct { fx32 m[9]; } Mtx33_01ffb00c;
typedef struct { fx32 v[6]; } Gear_01ffb00c;

typedef struct {
    Vec_01ffb00c pos;
    u8 padc[0x12 - 0xc];
    VecS_01ffb00c up;
    u8 pad18[2];
    u16 fa : 5;
    u16 flags : 4;
    u16 fb : 7;
    u8 pad1c[0x20 - 0x1c];
} Node_01ffb00c;

typedef struct { Node_01ffb00c *nodes; } Path_01ffb00c;
typedef struct { u8 pad0[0x2658]; Path_01ffb00c *path; } World_01ffb00c;

typedef struct { u8 pad0[0x24]; u8 f24; u8 pad25[3]; } Ent_01ffb00c;
typedef struct { s32 cur; s32 n; s32 f8; Ent_01ffb00c *tab; } Tab_01ffb00c;

typedef struct { u8 pad0[0x6c]; fx32 f6c; } Prm_01ffb00c;
typedef struct {
    u8 pad0[0x114];
    s32 f114;
    u8 pad118[3];
    u8 f11b;
} Drv_01ffb00c;

struct Fxo_01ffb00c {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34();
    virtual void v38(bool on);
};

typedef struct {
    u8 pad0[0x4 - 0x0];
    Vec_01ffb00c pos;
    Vec_01ffb00c right;
    Vec_01ffb00c up;
    Vec_01ffb00c dir;
    Vec_01ffb00c scl;
    u8 pad40[0x50 - 0x40];
    Vec_01ffb00c f50;
    u8 pad5c[0xd8 - 0x5c];
    Vec_01ffb00c right2;
    Vec_01ffb00c up2;
    Vec_01ffb00c dir2;
    u8 padfc[0x120 - 0xfc];
    u8 f120;
    u8 pad121[0x124 - 0x121];
    s32 f124;
    u8 pad128[0x13c - 0x128];
    s32 f13c;
    u8 pad140[0x1cc - 0x140];
    u8 f1cc;
    u8 pad1cd[0x1dc - 0x1cd];
    fx32 f1dc;
    u8 pad1e0[0x660 - 0x1e0];
    u8 f660;
    u8 f661;
    u8 pad662[0x664 - 0x662];
    s32 f664;
    u8 pad668[0x6a0 - 0x668];
    Prm_01ffb00c *f6a0;
    u8 pad6a4[0x6a8 - 0x6a4];
    fx32 f6a8;
    fx32 f6ac;
    fx32 f6b0;
    fx32 f6b4;
    fx32 f6b8;
    fx32 f6bc;
    fx32 f6c0;
    fx32 f6c4;
    fx32 f6c8;
    fx32 f6cc;
    fx32 f6d0;
    fx32 f6d4;
    u8 pad6d8[0x6e0 - 0x6d8];
    fx32 f6e0;
    fx32 f6e4;
    fx32 f6e8;
    u8 pad6ec[0x6f0 - 0x6ec];
    fx32 f6f0;
    fx32 f6f4;
    fx32 f6f8;
    u8 pad6fc[0x704 - 0x6fc];
    fx32 f704;
    fx32 f708;
    fx32 f70c;
    fx32 f710;
    fx32 f714;
    fx32 f718;
    u8 pad71c[0x720 - 0x71c];
    s32 f720;
    s32 f724;
    s32 f728;
    s32 f72c;
    u8 pad730[0x748 - 0x730];
    s32 f748;
    u8 pad74c[0x764 - 0x74c];
    Drv_01ffb00c *f764;
    u8 pad768[0x7a0 - 0x768];
    Fxo_01ffb00c *f7a0;
    u8 pad7a4[0x7fc - 0x7a4];
    s32 f7fc;
    fx32 f800;
    u8 pad804[0x814 - 0x804];
    s32 f814;
    u8 pad818[0x81c - 0x818];
    s32 f81c;
    u8 pad820[0x834 - 0x820];
    s32 f834;
    s32 f838;
    u8 pad83c[0x840 - 0x83c];
    fx32 f840;
    u8 f844;
    u8 f845;
    u8 f846;
    u8 pad847[0x854 - 0x847];
    fx32 f854;
    u8 f858;
    u8 f859;
    u8 f85a;
    u8 pad85b[0x85c - 0x85b];
    s32 f85c;
    s32 f860;
    u8 f864;
    u8 f865;
    u8 pad866[0x86c - 0x866];
    fx32 f86c;
    u8 pad870[0x8ac - 0x870];
    s32 f8ac;
    Vec_01ffb00c f8b0;
    fx32 f8bc;
    u8 f8c0;
    u8 pad8c1[0x8c4 - 0x8c1];
    fx32 f8c4;
    fx32 f8c8;
    fx32 f8cc;
    fx32 f8d0;
    Vec_01ffb00c f8d4;
    s32 f8e0;
    u8 pad8e4[0x908 - 0x8e4];
    s32 f908;
    s32 f90c;
    u8 pad910[0x91c - 0x910];
    s32 f91c;
    u8 pad920[0x938 - 0x920];
    s32 f938;
    u8 pad93c[0x958 - 0x93c];
    s32 f958;
    s32 f95c;
    s32 f960;
    u8 pad964[0x984 - 0x964];
    u8 f984;
    u8 pad985[0x9b0 - 0x985];
    s32 f9b0;
    fx32 f9b4;
    u8 pad9b8[0xa5c - 0x9b8];
    s32 fa5c;
    Vec_01ffb00c fa60;
    u8 pada6c[0xa78 - 0xa6c];
    u8 fa78;
    u8 pada79[0xad0 - 0xa79];
    s32 fad0;
    Vec_01ffb00c fad4;
    fx32 fae0;
    u8 padae4[0xb4c - 0xae4];
    fx32 fb4c;
    s32 fb50;
    u8 padb54[0xb60 - 0xb54];
    u8 fb60;
    u8 fb61;
    u8 fb62;
    u8 padb63[0xb7e - 0xb63];
    u8 fb7e;
    u8 padb7f[0xc6e - 0xb7f];
    u8 fc6e;
    u8 fc6f;
    u8 fc70;
} Kart_01ffb00c;

typedef struct { u8 pad0[0x24]; Kart_01ffb00c *f24; } Cam_01ffb00c;
typedef struct {
    u8 pad0[0x48];
    Cam_01ffb00c *f48;
    u8 pad4c[0x77c - 0x4c];
    s32 f77c;
} Game_01ffb00c;

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    s32 f18;
} Dbg_01ffb00c;

extern "C" {
extern World_01ffb00c *data_027e0070;
extern Tab_01ffb00c *data_027e0094;
extern Game_01ffb00c *data_027e006c;
extern Dbg_01ffb00c data_02114d84;
/* Table of fx32 tuning values. The u8 type keeps the read of entry 0 from
 * moving ahead of stores to stack temporaries. */
extern u8 data_02105d50;
extern const Gear_01ffb00c data_020ec3d0;
extern const s16 data_020fe5b8[];
extern u32 data_01ffff24;
extern u32 data_01ffff28;
extern u32 data_01ffff2c;
extern u32 data_01ffff30;
extern fx32 data_01ff90d8;
extern fx32 data_01ff90dc;

s32 func_02033c6c(World_01ffb00c *w, s32 i);
void func_020cdbe8(const Vec_01ffb00c *a, Vec_01ffb00c *b);
fx32 func_020cdacc(const Vec_01ffb00c *a, const Vec_01ffb00c *b);
fx32 func_020cdb88(const Vec_01ffb00c *a);
fx32 func_020ce1a4(fx32 a, fx32 b);
fx32 func_020cd8e8(fx32 a, fx32 b);
fx32 func_020cd8f4(fx32 a);
u16 func_020ce1dc(fx32 x);
void func_020cc738(Mtx33_01ffb00c *m, const Vec_01ffb00c *axis, fx32 s, fx32 c);
void func_020ccd04(const Vec_01ffb00c *v, const Mtx33_01ffb00c *m, Vec_01ffb00c *out);
void func_01ffeb98(const Mtx33_01ffb00c *a, const Mtx33_01ffb00c *b, Mtx33_01ffb00c *out);
void func_02037398(void);
void func_0205e118(u32 id, s32 a, s32 b);
void func_0205e194(u32 id);
void func_02029364(Kart_01ffb00c *o, s32 v);
Fx_01ffb00c func_02018a0c(s32 id);
void func_0202f60c(Drv_01ffb00c *p);
void func_0202f554(Drv_01ffb00c *p);
void func_01ffb00c(Kart_01ffb00c *o, Vec_01ffb00c *out, Mtx33_01ffb00c *mtx);
}

#define K_01ffb00c(o) (((fx32 *)&data_02105d50)[(o) / 4])
#define ABS_01ffb00c(a) ((a) < 0 ? -(a) : (a))
#define MAX_01ffb00c(a, b) ((a) >= (b) ? (a) : (b))

static inline fx32 FxMul_01ffb00c(fx32 a, fx32 b)
{
    return (fx32)(((s64)a * b + 0x800LL) >> 12);
}

/* |a| on a class type: the result is selected by address. */
static inline Fx_01ffb00c Neg_01ffb00c(const Fx_01ffb00c &a) { return Fx_01ffb00c(-a.v); }
#define FX_01ffb00c(a) (*(Fx_01ffb00c *)&(a))
static inline bool operator>(const Fx_01ffb00c &a, const Fx_01ffb00c &b) { return a.v > b.v; }
static inline bool operator<(const Fx_01ffb00c &a, const Fx_01ffb00c &b) { return a.v < b.v; }
static inline bool operator>=(const Fx_01ffb00c &a, const Fx_01ffb00c &b) { return a.v >= b.v; }
static inline bool operator<=(const Fx_01ffb00c &a, const Fx_01ffb00c &b) { return a.v <= b.v; }
static inline Fx_01ffb00c operator-(const Fx_01ffb00c &a) { return Fx_01ffb00c(-a.v); }
static inline Fx_01ffb00c operator*(const Fx_01ffb00c &a, const Fx_01ffb00c &b) { return Fx_01ffb00c(a.v * b.v); }
static inline bool operator==(const Fx_01ffb00c &a, const Fx_01ffb00c &b) { return a.v == b.v; }
static inline bool SameSignF_01ffb00c(const Fx_01ffb00c &a, const Fx_01ffb00c &b) { return (a.v & 0x80000000) == (b.v & 0x80000000); }
static inline fx32 AbsF_01ffb00c(Fx_01ffb00c &a, const Fx_01ffb00c &z)
{
    return (a < z ? -a : a).v;
}
static inline fx32 WithSign_01ffb00c(fx32 x, Fx_01ffb00c &a)
{
    return (x > K_01ffb00c(0xc) ? a : Neg_01ffb00c(a)).v;
}
static inline const Fx_01ffb00c &Abs_01ffb00c(const Fx_01ffb00c &a, const Fx_01ffb00c &z) { return a < z ? -a : a; }
#define ABSZ_01ffb00c(a, z) AbsF_01ffb00c(FX_01ffb00c(a), z)
static inline bool Gt_01ffb00c(fx32 a, fx32 b) { return a > b; }

static inline fx32 DegToRad_01ffb00c(fx32 a) { return (fx32)(((s64)a * 0x477d1a9LL + 0x80000000LL) >> 32); }
static inline fx32 TopScale_01ffb00c(s32 id) { return func_02018a0c(id).v; }
static inline Vec_01ffb00c Add_01ffb00c(const Vec_01ffb00c &a, const Vec_01ffb00c &b)
{
    return Vec_01ffb00c(a.x + b.x, a.y + b.y, a.z + b.z);
}

static inline Vec_01ffb00c Sub_01ffb00c(const Vec_01ffb00c &a, const Vec_01ffb00c &b)
{
    return Vec_01ffb00c(a.x - b.x, a.y - b.y, a.z - b.z);
}

static inline Vec_01ffb00c Neg_01ffb00c(const Vec_01ffb00c &a)
{
    return Vec_01ffb00c(-a.x, -a.y, -a.z);
}

static inline Vec_01ffb00c Scale_01ffb00c(const Vec_01ffb00c &a, fx32 s)
{
    return Vec_01ffb00c(FxMul_01ffb00c(a.x, s), FxMul_01ffb00c(a.y, s), FxMul_01ffb00c(a.z, s));
}

static inline Vec_01ffb00c ScaleR_01ffb00c(const Vec_01ffb00c &a, const fx32 &s)
{
    return Vec_01ffb00c(FxMul_01ffb00c(a.x, s), FxMul_01ffb00c(a.y, s), FxMul_01ffb00c(a.z, s));
}

static inline void AddEq_01ffb00c(Vec_01ffb00c &a, const Vec_01ffb00c &b)
{
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
}

static inline void SubEq_01ffb00c(Vec_01ffb00c &a, const Vec_01ffb00c &b)
{
    a.x -= b.x;
    a.y -= b.y;
    a.z -= b.z;
}

static inline void MulEq_01ffb00c(Vec_01ffb00c &a, fx32 s)
{
    a.x = FxMul_01ffb00c(a.x, s);
    a.y = FxMul_01ffb00c(a.y, s);
    a.z = FxMul_01ffb00c(a.z, s);
}

static inline Vec_01ffb00c Normalized_01ffb00c(const Vec_01ffb00c &a)
{
    Vec_01ffb00c n(a);
    func_020cdbe8(&n, &n);
    return Vec_01ffb00c(n);
}

static inline Vec_01ffb00c WithLen_01ffb00c(const Vec_01ffb00c &a, fx32 len)
{
    Vec_01ffb00c n(a);
    func_020cdbe8(&n, &n);
    return Vec_01ffb00c(FxMul_01ffb00c(n.x, len), FxMul_01ffb00c(n.y, len), FxMul_01ffb00c(n.z, len));
}

static inline Vec_01ffb00c Scale2_01ffb00c(const Vec_01ffb00c &a, fx32 s, fx32 t)
{
    Vec_01ffb00c r(a);
    MulEq_01ffb00c(r, s);
    return Scale_01ffb00c(r, t);
}

static inline Vec_01ffb00c ScaleC_01ffb00c(const Vec_01ffb00c &a, fx32 s)
{
    Vec_01ffb00c r(a);
    MulEq_01ffb00c(r, s);
    return Vec_01ffb00c(r);
}

static inline void AddScaled_01ffb00c(Vec_01ffb00c &a, const Vec_01ffb00c &b, fx32 s)
{
    Vec_01ffb00c r(b);
    MulEq_01ffb00c(r, s);
    AddEq_01ffb00c(a, r);
}

static inline BOOL IsTrick_01ffb00c(const Drv_01ffb00c *p)
{
    return p->f114 == 1 || p->f114 == 2;
}

static inline BOOL IsNorm_01ffb00c(const Drv_01ffb00c *p)
{
    return p->f114 == 0 || p->f114 == 3;
}

static inline BOOL IsAir_01ffb00c(const Kart_01ffb00c *o)
{
    return o->f814 == 2 || o->f814 == 1;
}

#define SameSign_01ffb00c(a, b) (((a) & 0x80000000) == ((b) & 0x80000000))

static inline BOOL TabFlag_01ffb00c(void)
{
    return data_027e0094->tab[data_027e0094->cur].f24;
}

static inline BOOL IsStraight_01ffb00c(const Kart_01ffb00c *o, Fx_01ffb00c &a) { return K_01ffb00c(0x1c8) == o->f840 && (a < FX_01ffb00c(K_01ffb00c(0x1c4)) ? -a : a) < Fx_01ffb00c(DegToRad_01ffb00c(o->f6f8)); }
static inline void EndDrift_01ffb00c(Kart_01ffb00c *o)
{
    o->f8cc = 0;
    o->f85a = 0;
    o->f8c0 = 0;
    o->f8d0 = 0;
}

static inline void Boost_01ffb00c(Kart_01ffb00c *o, fx32 m)
{
    s32 t;
    if (o->f854 < m)
        o->f854 = m;
    t = (m * (o->f72c / 4)) >> 12;
    if (o->f91c < t)
        o->f91c = t;
    func_02029364(o, 1);
    if (data_02114d84.f14 != 0 && o->f814 != 2) {
        o->f91c += 2500;
        if (o->f91c > o->f72c)
            o->f91c = o->f72c;
    }
    if (o->f834 == 0)
        func_0205e118(0xcb11cc6a, 0, 0);
}

static inline u16 RadToIdx_01ffb00c(s64 r)
{
    s64 t = r; t = t * 0x28be60db9391ULL; return (u16)((t + 0x80000000000ULL) >> 44);
}

static inline void Rot_01ffb00c(Mtx33_01ffb00c *m, const Vec_01ffb00c *axis, const fx32 &a)
{
    u16 i = RadToIdx_01ffb00c(a);
    func_020cc738(m, axis, data_020fe5b8[(i >> 4) * 2], data_020fe5b8[(i >> 4) * 2 + 1]);
}

void func_01ffb00c(Kart_01ffb00c *o, Vec_01ffb00c *out, Mtx33_01ffb00c *mtx)
{
    fx32 acc;
    fx32 lim;

    if (o->fa5c != 0) {
        acc = func_020ce1a4(o->f6d0, K_01ffb00c(0xc8));
        lim = func_020ce1a4(o->f6d4, K_01ffb00c(0x4c));
    } else {
        acc = o->f6d0;
        lim = o->f6d4;
        if (o->f840 != 0 && !SameSign_01ffb00c(o->f8c8, o->f840)) {
            acc = func_020ce1a4(acc, func_020cd8e8(lim - ABS_01ffb00c(o->f8c8), lim));
        }
    }
    if ((IsTrick_01ffb00c(o->f764) || o->f958 > 0 || o->f7fc != 0) && !o->fa78) {
        s32 n = o->fb50;
        n = func_02033c6c(data_027e0070, n);
        n = func_02033c6c(data_027e0070, n);
        Vec_01ffb00c d = Sub_01ffb00c(data_027e0070->path->nodes[n].pos, o->f50);
        fx32 c;
        func_020cdbe8(&d, &d);
        c = func_020cdacc(&o->right2, &d);
        if ((c < 0 || c > 0) && func_020cdacc(&o->dir2, &d) > 0) {
            Fx_01ffb00c v(-FxMul_01ffb00c(c, 0x2400));
            o->f800 = func_020ce1a4(o->f800, 0xd9a);
            o->f800 += func_020ce1a4(v.v, K_01ffb00c(0xf8));
            if (IsTrick_01ffb00c(o->f764) || FX_01ffb00c(K_01ffb00c(0x10)) == FX_01ffb00c(o->f840)
                || (Abs_01ffb00c(v, FX_01ffb00c(K_01ffb00c(0))) > Abs_01ffb00c(FX_01ffb00c(o->f840), FX_01ffb00c(K_01ffb00c(0x44)))
                    && SameSignF_01ffb00c(FX_01ffb00c(o->f840), v))) {
                o->f840 = o->f800;
                lim = func_020ce1a4(lim, 0x1800);
            }
        }
        if (!IsNorm_01ffb00c(o->f764) || o->f958 > 0) {
            o->f7fc = 0x3c;
        } else {
            o->f7fc--;
        }
        if (o->f8ac != 0) {
            o->f8ac--;
        }
    } else {
        o->f800 = 0;
    }

    if (o->f840 < K_01ffb00c(0x18)) {
        fx32 m = func_020ce1a4(lim, ABS_01ffb00c(o->f840));
        if (FX_01ffb00c(o->f8c8) <= m) {
            o->f8c8 += acc;
        } else {
            o->f8c8 = func_020ce1a4(o->f8c8, o->f6e0);
        }
        if (o->f8c8 > lim) {
            o->f8c8 = lim;
        }
    } else if (o->f840 > K_01ffb00c(4)) {
        fx32 m = func_020ce1a4(-lim, ABS_01ffb00c(o->f840));
        if (FX_01ffb00c(o->f8c8) >= m) {
            o->f8c8 -= acc;
        } else {
            o->f8c8 = func_020ce1a4(o->f8c8, o->f6e0);
        }
        if (o->f8c8 < -lim) {
            o->f8c8 = -lim;
        }
    } else {
        Fx_01ffb00c t(ABS_01ffb00c(o->f8c8) - K_01ffb00c(0xe4));
        if (t.v < K_01ffb00c(0x1c0)) {
            t.v = 0;
        }
        o->f8c8 = WithSign_01ffb00c(o->f8c8, t);
    }

    Fx_01ffb00c steer(0);
    if ((o->f908 != 0 || o->f90c != 0) && !TabFlag_01ffb00c()) {
        steer.v = func_020cdacc(&o->right, &o->f8d4);
        steer.v = func_020ce1a4(steer.v, 0x133);
        if (AbsF_01ffb00c(steer, FX_01ffb00c(K_01ffb00c(0x1f0))) < K_01ffb00c(0x1e8)) {
            o->f90c = 0;
        }
        if (steer > 0x8f) {
            steer.v = 0x8f;
        } else if (steer < -0x8f) {
            steer.v = -0x8f;
        }
        if (o->f90c != 0) {
            o->f90c--;
        }
        if (o->f840 != 0 && o->f908 == 0 && SameSign_01ffb00c(steer.v, o->f840)) {
            steer.v = 0;
        }
    }
    if (ABS_01ffb00c(o->f8c4) < K_01ffb00c(0x1e4)) {
        o->f8c8 = func_020ce1a4(o->f8c8, ABS_01ffb00c(o->f8c4));
    }

    if (o->f120) {
        o->fad0 = 0;
        if (o->f846 && o->f840 != 0
            && Gt_01ffb00c(ABSZ_01ffb00c(o->f8c8, FX_01ffb00c(K_01ffb00c(0x1e0))), func_020ce1a4(lim, K_01ffb00c(0x1dc)))
            && !o->f85a && !o->fa78 && o->f7fc == 0) {
            o->f8cc = 0;
            o->f85a = 1;
            o->f8c0 = 1;
            o->f860 = 0x2d;
            if (func_020cdacc(&o->fa60, &o->f8d4) < 0 && !TabFlag_01ffb00c()) {
                o->f864 = 1;
            } else {
                o->f864 = 0;
            }
            if (o->f840 > K_01ffb00c(0x1d4)) {
                o->f865 = 1;
            } else {
                o->f865 = 0;
            }
            if (data_027e006c->f48->f24 == o) {
                func_02037398();
            }
            if (o->f834 == 0) {
                func_0205e118(0x3ee668be, 0, 0);
                o->fb7e = 1;
            }
        }

        Vec_01ffb00c vel(o->fa60);
        Vec_01ffb00c fwd(o->dir2);
        Vec_01ffb00c up(o->up2);
        Vec_01ffb00c rt(o->right2);

        if (o->f85a) {
            if ((data_027e0070->path->nodes[o->fb50].flags & 3) || TabFlag_01ffb00c()) {
                o->f860 = 0x3c;
            } else if (o->f860 != 0) {
                o->f860--;
            }
            fx32 c = func_020cdacc(&Vec_01ffb00c(data_027e0070->path->nodes[o->f8e0].up), &o->dir);
            c = c < K_01ffb00c(0x1d0) ? -0x1000 : c > K_01ffb00c(0x1cc) ? 0x1000 : c;
            Fx_01ffb00c ang((fx32)(((u64)0x6487f * (u32)func_020ce1dc(c) + 0x80000ULL) >> 20) - 0x1922);
            Vec_01ffb00c dir;
            if ((o->f834 != 1 && (data_027e0070->path->nodes[o->fb50].flags & 8)) || TabFlag_01ffb00c()) {
                dir = Normalized_01ffb00c(o->fa60);
            } else {
                dir = o->f8d4;
            }
            if (o->f864) {
                dir = Neg_01ffb00c(dir);
            }
            if (IsStraight_01ffb00c(o, ang)) {
                if (o->f8cc >= K_01ffb00c(0xb0)) {
                    o->f8cc += o->f6e4;
                } else {
                    o->f8cc -= o->f6e4;
                }
            } else if (o->f840 < K_01ffb00c(0xac)) {
                o->f8cc += o->f6e4;
            } else if (o->f840 > K_01ffb00c(0xa8)) {
                o->f8cc -= o->f6e4;
            }
            if (o->f8cc > o->f6e8) {
                o->f8cc = o->f6e8;
            }
            if (o->f8cc < -o->f6e8) {
                o->f8cc = -o->f6e8;
            }
            if (o->f814 != 1) {
                fx32 k = o->f6f4;
                dir = Add_01ffb00c(Scale_01ffb00c(dir, 0x1000 - k), Scale_01ffb00c(fwd, k));
                AddEq_01ffb00c(dir, ScaleR_01ffb00c(Scale_01ffb00c(data_027e0070->path->nodes[o->f8e0].up,
                    func_020cdacc(&rt, &Normalized_01ffb00c(o->fa60))), K_01ffb00c(0x1ac)));
            }
            Vec_01ffb00c t = WithLen_01ffb00c(*(Vec_01ffb00c *)(fx32 *)&dir, func_020cdb88(&vel));
            if (o->f814 != 1) {
                Fx_01ffb00c a(o->f6f0);
                Fx_01ffb00c b(0xfc3);
                fx32 k = (o->fb60 ? b : a).v;
                fx32 r = func_020cd8e8(o->f85c << 12, 0x1e000);
                if (r > K_01ffb00c(0x1a4)) {
                    r = 0x1000;
                }
                k += func_020ce1a4(0x1000 - r, 0x1000 - k);
                vel = Add_01ffb00c(Scale_01ffb00c(vel, k), Scale_01ffb00c(t, 0x1000 - k));
            } else {
                vel = t;
            }
            if (func_020cdb88(&vel) < 0x3000 || (data_02114d84.f18 != 0 && IsAir_01ffb00c(o))) {
                EndDrift_01ffb00c(o);
                o->f8b0 = Normalized_01ffb00c(vel);
                o->f8bc = 0x1000;
            }
            if ((o->f85a && !o->f845) || o->f860 == 0) {
                EndDrift_01ffb00c(o);
                o->f8b0 = Normalized_01ffb00c(vel);
                o->f90c = 0x1e;
                if (o->fc6e && o->f85c > o->f720) {
                    fx32 m = o->fc70 && o->f85c > o->f728 ? 0x1000 : o->fc6f && o->f85c > o->f724 ? 0x800 : 0x266;
                    o->f8bc = 0;
                    vel = t;
                    Boost_01ffb00c(o, m);
                } else {
                    o->f8bc = 0x1000;
                    o->f86c = 0;
                }
            }
            o->f85c++;
        } else {
            fx32 k = o->f8bc;
            if (k != 0) {
                vel = Add_01ffb00c(Scale_01ffb00c(Scale_01ffb00c(o->f8b0, func_020cdb88(&vel)), k), Scale_01ffb00c(vel, 0x1000 - k));
                o->f8bc -= 0x19a;
                if (o->f8bc < K_01ffb00c(0x9c)) {
                    o->f8bc = 0;
                }
            }
            o->f8cc = 0;
            o->f8d0 = 0;
            o->f85c = 0;
        }

        fx32 df = func_020cdacc(&vel, &fwd);
        fx32 dr = func_020cdacc(&vel, &rt);
        if (o->f85a || o->f908 != 0) {
            o->fa78 = 0;
        } else {
            o->fa78 = df < K_01ffb00c(0x98) ? 1 : 0;
        }
        fx32 grip = o->f7fc != 0 ? 0x99a : !o->f85a && o->f814 != 1 ? func_020ce1a4(o->f704, o->f86c) : o->f708;
        o->f86c += 0x29;
        if (o->fb60 && o->f86c > K_01ffb00c(0x94)) {
            o->f86c = 0x19a;
        } else if (o->f86c > K_01ffb00c(0x90)) {
            o->f86c = 0x1000;
        }
        SubEq_01ffb00c(vel, Scale2_01ffb00c(rt, dr, grip));

        fx32 top;
        fx32 pw;
        if (o->f814 == 2) {
            pw = o->f6bc;
            top = func_020ce1a4(o->f6b8, o->f854) + 0x12000;
        } else if (o->f814 == 1) {
            pw = o->f6b4;
            top = func_020ce1a4(o->f6b0, o->f854) + 0x11000;
        } else {
            pw = o->f6ac;
            top = o->f6a8;
            if (o->f838 == 3 && o->fa5c != 0) {
                top += 0x1800;
            }
        }
        if (o->f834 == 1) {
            top = func_020ce1a4(top, o->f6a0->f6c);
        }
        if (o->f95c > 0) {
            top = func_020ce1a4(top, 0xc00);
        }
        o->f764->f11b = o->f95c > 0 ? 1 : 0;
        o->f7a0->v38(o->f95c > 0);
        if (o->f960 > 0) {
            top = func_020ce1a4(top, 0xc00);
        }
        if (o->f958 > 0) {
            top = func_020ce1a4(top, TopScale_01ffb00c(o->f938));
        }
        fx32 q = (Fx_01ffb00c(func_020cd8e8(o->f8c4, o->f6a8)) * FX_01ffb00c(o->f748)).v;
        s32 gear = q >> 12;
        fx32 frac;
        if (gear < 0) {
            gear = 0;
            frac = 0;
        } else if (gear >= o->f748) {
            gear = o->f748 - 1;
            frac = 0x1000;
        } else {
            frac = q & K_01ffb00c(0x8c);
        }
        if (o->f9b0 != gear) {
            if (o->f9b0 < gear) {
                o->f81c = 1;
            } else {
                o->f81c = 0;
            }
        }
        o->f9b0 = gear;
        if (data_027e006c->f77c != 1) {
            if (gear != 0) {
                Gear_01ffb00c tab = data_020ec3d0;
                if (gear >= 6) {
                    gear = 5;
                }
                fx32 base = tab.v[gear];
                frac = func_020ce1a4(frac, 0x1000 - base); frac += base;
            }
            if (o->fa78) {
                o->f9b4 = func_020cd8e8(o->f8c4, o->f6c0);
                if (o->f9b4 < K_01ffb00c(0x84)) {
                    o->f9b4 = 0;
                } else if (o->f9b4 > K_01ffb00c(0x80)) {
                    o->f9b4 = 0x1000;
                }
                o->f9b4 = func_020ce1a4(o->f9b4, 0x99a);
            } else {
                o->f9b4 = frac;
            }
        }
        if (o->f845 && !o->f844 && !o->f85a && !IsAir_01ffb00c(o)) {
            if (df > K_01ffb00c(0x7c)) {
                pw = func_020ce1a4(-o->f6cc, df);
            } else {
                pw = func_020ce1a4(-o->f6c4, o->f6c0 + df);
                o->fa78 = 1;
            }
        } else if (!o->f844 || df >= top) {
            pw = func_020ce1a4(-o->f6c8, df);
        }
        if (o->f85a) {
            pw = func_020ce1a4(pw, o->f70c);
        }
        if (!(data_01ffff30 & 1)) {
            *(fx32 *)&data_01ff90dc = 0xe66;
            data_01ffff30 |= 1;
        }
        if (!(data_01ffff2c & 1)) {
            *(fx32 *)&data_01ff90d8 = 0x800;
            data_01ffff2c |= 1;
        }
        if (!IsAir_01ffb00c(o) && frac > data_01ff90dc) {
            fx32 s = 0x1000 - func_020ce1a4(frac - data_01ff90dc, func_020cd8f4(0x1000 - data_01ff90dc));
            if (s < data_01ff90d8) {
                s = data_01ff90d8;
            }
            pw = func_020ce1a4(pw, s);
        }
        AddScaled_01ffb00c(vel, fwd, pw);
        if (top < func_020cdb88(&vel)) {
            func_020cdbe8(&vel, &vel);
            MulEq_01ffb00c(vel, top);
        }
        o->scl.x = 0x1000;
        o->scl.y = 0x1000;
        o->scl.z = 0x1000;
        o->fa60 = vel;
        fx32 yaw = o->f8c8 + o->f8cc;
        if (!o->fa78) {
            Rot_01ffb00c(mtx, &up, yaw + steer.v);
            o->fb4c = yaw;
        } else {
            yaw = -yaw;
            Rot_01ffb00c(mtx, &up, yaw + steer.v);
            o->fb4c = yaw;
        }
    } else {
        if (o->fad0 == 1) {
            if (o->f124 <= 10) {
                o->fad0 = 2;
                Vec_01ffb00c d(o->fad4.x - o->pos.x, o->fad4.y - o->pos.y, o->fad4.z - o->pos.z); d.y = 0;
                o->fae0 = func_020cdb88(&d);
            } else { o->fad0 = 0; }
        }
        if (o->f124 == 6) {
            func_0202f60c(o->f764);
            o->f661 = 1;
        }
        if (!o->f1cc || o->f1dc > 0x64000) {
            o->f660 = 1;
        }
        if (o->fad0 == 2) {
            o->f664 = 0;
            fx32 dx = ABS_01ffb00c(o->pos.x - o->fad4.x);
            fx32 dy = ABS_01ffb00c(o->pos.y - o->fad4.y);
            fx32 dz = ABS_01ffb00c(o->pos.z - o->fad4.z);
            if (MAX_01ffb00c(dx, MAX_01ffb00c(dy, dz)) < 0x32000) {
                o->fad0 = 0;
            } else if (o->f13c != 0) {
                o->fad0 = 0;
                o->f984 = 1;
            } else {
                if (!(data_01ffff28 & 1)) {
                    data_01ffff28 |= 1;
                }
                Vec_01ffb00c e(o->fad4.x - o->pos.x, o->fad4.y - o->pos.y, o->fad4.z - o->pos.z); e.y = 0;
                fx32 h = func_020cdb88(&e);
                fx32 tx = o->fad4.x;
                fx32 ty = o->fad4.y;
                fx32 tz = o->fad4.z;
                if (!(data_01ffff24 & 1)) {
                    data_01ffff24 |= 1;
                }
                h = func_020ce1a4(h, K_01ffb00c(0x78));
                if (h < K_01ffb00c(0x74)) {
                    h = 0;
                }
                ty += h;
                Vec_01ffb00c d(tx - o->pos.x, ty - o->pos.y, tz - o->pos.z);
                func_020cdbe8(&d, &d);
                fx32 len = func_020cdb88(&o->fa60);
                if (len < 0xc000) {
                    len = 0xc000;
                }
                o->fa60 = ScaleC_01ffb00c(d, len);
                o->fb4c = FxMul_01ffb00c(func_020cdacc(&o->right2, &d), 0x52);
                AddEq_01ffb00c(o->fad4, Scale2_01ffb00c(o->right, o->f8c8, o->f714));
            }
        }
        s32 n = o->fad0 == 2 ? 6 : 10;
        Rot_01ffb00c(mtx, &o->up2, o->fb4c + steer.v);
        o->fb4c = func_020ce1a4(o->fb4c, 0xf9a);
        Mtx33_01ffb00c m;
        Rot_01ffb00c(&m, &o->right2, n);
        func_01ffeb98(mtx, &m, mtx);
        AddEq_01ffb00c(o->fa60, Scale2_01ffb00c(o->right, o->f8c8, o->f710));
    }

    if (o->f834 == 0 && !o->f85a && o->fb7e == 1) {
        func_0205e194(0x3ee668be);
        o->fb7e = 0;
    }
    fx32 prev = o->f8c4;
    if (data_027e006c->f77c == 1) {
        o->fa60.x = 0;
        o->fa60.z = 0;
    }
    o->f8c4 = func_020cdb88(&o->fa60);
    if (K_01ffb00c(0x64) == prev && K_01ffb00c(0x6c) != o->f8c4 && (o->f844 || o->f845)) {
        func_0202f554(o->f764);
    }
    fx32 g = o->f858 ? 0x133 : o->f859 ? -0x133 : 0;
    Vec_01ffb00c grav(0, 0x1000, 0);
    if (o->fb61 && (o->f120 == 1 || o->f124 < 0x1e)) {
        func_020ccd04(&grav, (const Mtx33_01ffb00c *)&o->right2, &grav);
        o->fb62 = 0;
    } else {
        o->fb62 = 1;
    }
    MulEq_01ffb00c(grav, o->f718 + g);
    AddEq_01ffb00c(o->fa60, grav);
    if (o->f120 && o->f8c4 < K_01ffb00c(0x130) && (!o->f844 || o->fa78) && (!o->f845 || o->fa78 != 1)) {
        o->f8c4 = 0;
        o->fa60.x = 0;
        o->fa60.y = 0;
        o->fa60.z = 0;
    }
    *out = o->fa60;
}
