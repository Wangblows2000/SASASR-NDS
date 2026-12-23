// flags: -O3,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>

static inline fx32 FxMul_0201be88(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

struct Vec_0201be88 {
    fx32 x, y, z;
    Vec_0201be88() {}
    Vec_0201be88(fx32 ax, fx32 ay, fx32 az) : x(ax), y(ay), z(az) {}
    Vec_0201be88 &operator=(const Vec_0201be88 &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
    Vec_0201be88 operator*(fx32 s) const
    {
        return Vec_0201be88(FxMul_0201be88(x, s), FxMul_0201be88(y, s), FxMul_0201be88(z, s));
    }
    Vec_0201be88 operator+(const Vec_0201be88 &o) const
    {
        return Vec_0201be88(x + o.x, y + o.y, z + o.z);
    }
};

struct Quat_0201be88 {
    fx32 x, y, z, w;
    Quat_0201be88 &operator=(const Quat_0201be88 &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }
};

typedef struct {
    fx32 m[9];
} Mtx_0201be88;

struct Key_0201be88 {
    Vec_0201be88 pos;
    Vec_0201be88 v0c;
    Vec_0201be88 v18;
    Quat_0201be88 q;
    s32 f34;
    s32 f38;
    s32 f3c;
    s32 f40;
    Mtx_0201be88 m;
};

typedef struct {
    s32 f0;
    s32 f4;
    Vec_0201be88 pos;
    Vec_0201be88 v0c;
    Vec_0201be88 v18;
    Quat_0201be88 q;
} Src_0201be88;

struct Obj_0201be88 {
    u8 pad0[0xc];
    Key_0201be88 cur;
    Key_0201be88 prev;
    Vec_0201be88 fdc;
    Vec_0201be88 fe8;
    Vec_0201be88 ff4;
    Quat_0201be88 q100;
    s32 f110;
    s32 f114;
    s32 f118;
    s32 f11c;
    Mtx_0201be88 m120;
    u8 pad144[0x150 - 0x144];
    s32 f150;
};

typedef struct {
    u8 pad0[4];
    fx32 f4;
    u8 pad8[0xc - 8];
    fx32 fc;
    fx32 f10;
    u8 pad14[0x18 - 0x14];
    fx32 f18;
} Data_0201be88;

extern "C" {
extern Data_0201be88 kNetInterpolatorTuning;
fx32 FX_Div(fx32 a, fx32 b);
fx32 VEC_DotProduct(const Vec_0201be88 *a, const Vec_0201be88 *b);
void Quat_Slerp(Quat_0201be88 *out, const Quat_0201be88 *a, const s32 *t);
void Quat_ToMtx33(const Quat_0201be88 *q, Mtx_0201be88 *m);
void NetInterpolator_AddSample(Obj_0201be88 *o, s32 time, u8 ext, const Src_0201be88 *src);
}

#pragma thumb on

static inline void Scale_0201be88(s32 *out, const Vec_0201be88 *v, fx32 s)
{
    fx32 z = FxMul_0201be88(v->z, s);
    fx32 y = FxMul_0201be88(v->y, s);
    fx32 x = FxMul_0201be88(v->x, s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Add_0201be88(s32 *out, const Vec_0201be88 *a, const Vec_0201be88 *b)
{
    fx32 z = a->z + b->z;
    fx32 y = a->y + b->y;
    fx32 x = a->x + b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

void NetInterpolator_AddSample(Obj_0201be88 *o, s32 time, u8 ext, const Src_0201be88 *src)
{
    Vec_0201be88 a;
    Vec_0201be88 b;
    Vec_0201be88 p;
    Vec_0201be88 q;
    Vec_0201be88 e;
    Vec_0201be88 h;
    Vec_0201be88 e2;
    Vec_0201be88 e1;
    Vec_0201be88 h2;
    Vec_0201be88 h1;
    Vec_0201be88 r3;
    Vec_0201be88 r2;
    Vec_0201be88 r1;
    Vec_0201be88 s3;
    Vec_0201be88 s2;
    Vec_0201be88 s1;
    Vec_0201be88 t3;
    Vec_0201be88 t2;
    Vec_0201be88 t1;
    fx32 s;
    fx32 d1;
    fx32 d0;
    fx32 t;
    fx32 sum;

    t = o->f114;
    sum = o->prev.f38 + t;
    if (kNetInterpolatorTuning.f18 != sum)
        t = FX_Div(t, sum);
    s = 0x1000 - t;
    d0 = (time - o->prev.f34) << 12;
    d1 = (time - o->f110) << 12;
    Scale_0201be88((s32 *)&a, &o->prev.v0c, d0);
    Scale_0201be88((s32 *)&b, &o->fe8, d1);
    Add_0201be88((s32 *)&p, &o->prev.pos, &a);
    Add_0201be88((s32 *)&q, &o->fdc, &b);
    if (ext) {
        Scale_0201be88((s32 *)&e1, &o->prev.v18, d0);
        Scale_0201be88((s32 *)&e2, &e1, d0);
        Scale_0201be88((s32 *)&e, &e2, kNetInterpolatorTuning.f4);
        Scale_0201be88((s32 *)&h1, &o->ff4, d1);
        Scale_0201be88((s32 *)&h2, &h1, d1);
        Scale_0201be88((s32 *)&h, &h2, kNetInterpolatorTuning.f10);
        if (VEC_DotProduct(&a, &e) >= 0) {
            p.x += e.x;
            p.y += e.y;
            p.z += e.z;
        }
        if (VEC_DotProduct(&b, &h) >= 0) {
            q.x += h.x;
            q.y += h.y;
            q.z += h.z;
        }
    }
    Scale_0201be88((s32 *)&r1, &q, t);
    Scale_0201be88((s32 *)&r2, &p, s);
    Add_0201be88((s32 *)&r3, &r2, &r1);
    o->fdc = r3;
    Scale_0201be88((s32 *)&s1, &o->fe8, t);
    Scale_0201be88((s32 *)&s2, &o->prev.v0c, s);
    Add_0201be88((s32 *)&s3, &s2, &s1);
    o->fe8 = s3;
    Scale_0201be88((s32 *)&t1, &o->ff4, t);
    Scale_0201be88((s32 *)&t2, &o->prev.v18, s);
    Add_0201be88((s32 *)&t3, &t2, &t1);
    o->ff4 = t3;
    {
        s32 tt = s;
        Quat_Slerp(&o->q100, &o->prev.q, &tt);
    }
    Quat_ToMtx33(&o->q100, &o->m120);
    o->f114 += o->prev.f38;
    if (o->f114 > kNetInterpolatorTuning.fc)
        o->f114 = 0x1000;
    o->f110 = time;
    o->f11c = time;
    o->f118 = o->f114;
    o->prev = o->cur;
    o->cur.pos = src->pos;
    o->cur.v0c = src->v0c;
    o->cur.v18 = src->v18;
    o->cur.q = src->q;
    o->cur.f34 = src->f0;
    o->cur.f38 = 0;
    o->cur.f40 = time;
    o->cur.f3c = o->f150;
    Quat_ToMtx33(&o->cur.q, &o->cur.m);
}

#pragma thumb reset
