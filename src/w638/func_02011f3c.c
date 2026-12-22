// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Vec_02011f3c {
    fx32 x, y, z;
    Vec_02011f3c() {}
    Vec_02011f3c(const Vec_02011f3c &o) : x(o.x), y(o.y), z(o.z) {}
    Vec_02011f3c &operator=(const Vec_02011f3c &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

typedef struct {
    fx32 x, y, z;
    s16 v[3];
    u8 pad12[0x20 - 0x12];
} Ent_02011f3c;

typedef struct {
    Ent_02011f3c *e;
} Tab_02011f3c;

typedef struct {
    u8 pad0[0x2658];
    Tab_02011f3c *f2658;
} G_02011f3c;

typedef struct {
    u8 pad0[0x38];
    fx32 f38;
} Prm_02011f3c;

typedef struct {
    u8 pad0[0x50];
    fx32 f50;
    u8 pad54[4];
    s32 f58;
} Cam_02011f3c;

typedef struct {
    u8 pad0[0xc];
    fx32 fc;
    u8 pad10[0x20 - 0x10];
    s32 f20;
    u8 pad24[4];
} Hit_02011f3c;

extern "C" {
extern G_02011f3c *data_027e0070;
extern Prm_02011f3c data_02103ff4;
extern u32 data_02114660;
extern fx32 data_0210405c;
s32 func_02033c6c(G_02011f3c *g, s32 idx);
s32 func_02033cbc(G_02011f3c *g, s32 idx);
fx32 func_020ce1a4(fx32 a, fx32 b);
BOOL func_01ffe080(G_02011f3c *g, const Vec_02011f3c *a, const Vec_02011f3c *b, s32 f, Hit_02011f3c *hit, fx32 r);
}

static inline fx32 FxMul_02011f3c(fx32 a, s64 b)
{
    return (fx32)(((u64)(s64)a * (u64)b + 0x800ULL) >> 12);
}

static inline void Set_02011f3c(s32 *o, s32 x, s32 y, s32 z)
{
    o[0] = x;
    o[1] = y;
    o[2] = z;
}

static inline fx32 Sum_02011f3c(fx32 a, fx32 b, fx32 c, fx32 d)
{
    fx32 r = a + b;
    r += c;
    r += d;
    return r;
}

#pragma thumb on

extern "C" BOOL func_02011f3c(Cam_02011f3c *c, s32 idx, s32 flag, Vec_02011f3c *out)
{
    Hit_02011f3c hit;
    Vec_02011f3c pos;
    Vec_02011f3c ofs;
    Vec_02011f3c dir;
    Ent_02011f3c *tab;
    Ent_02011f3c *e2;
    s32 i2;
    Ent_02011f3c *e0;
    fx32 h;
    Ent_02011f3c *ep;
    s32 i1;
    fx32 b;
    s64 k;
    s32 sx;
    fx32 t;
    Ent_02011f3c *e1;
    fx32 a3;
    s32 sy;
    s32 sz;
    fx32 w2;
    s16 *v;
    fx32 a;
    fx32 wp;
    fx32 t2;
    s32 i0;
    fx32 w0;

    if (!(data_02114660 & 1)) {
        data_0210405c = 0x32000;
        data_02114660 |= 1;
    }
    i1 = func_02033c6c(data_027e0070, idx);
    i2 = func_02033c6c(data_027e0070, i1);
    i0 = func_02033cbc(data_027e0070, idx);
    tab = data_027e0070->f2658->e;
    e0 = &tab[idx];
    v = e0->v;
    sx = v[0];
    sy = v[1];
    sz = v[2];
    e2 = &tab[i2];
    e1 = &tab[i1];
    ep = &tab[i0];
    t = c->f50;
    t2 = func_020ce1a4(t, t);
    h = func_020ce1a4(func_020ce1a4(t, 0x800), 0x1000 - t);
    a = func_020ce1a4(t, h);
    a3 = func_020ce1a4(a, 0x3000);
    b = a3 + t2;
    w0 = data_02103ff4.f38 - b;
    w2 = -a;
    pos.x = Sum_02011f3c(func_020ce1a4(wp = a - h, ep->x), func_020ce1a4(w0, e0->x), func_020ce1a4(b + h, e1->x), func_020ce1a4(w2, e2->x));
    pos.y = Sum_02011f3c(func_020ce1a4(wp, ep->y), func_020ce1a4(w0, e0->y), func_020ce1a4(b + h, e1->y), func_020ce1a4(w2, e2->y));
    pos.z = Sum_02011f3c(func_020ce1a4(wp, ep->z), func_020ce1a4(w0, e0->z), func_020ce1a4(b + h, e1->z), func_020ce1a4(w2, e2->z));
    k = data_0210405c;
    ((s32 *)&ofs)[0] = FxMul_02011f3c(sx, k);
    ((s32 *)&ofs)[1] = FxMul_02011f3c(sy, k);
    ((s32 *)&ofs)[2] = FxMul_02011f3c(sz, k);
    pos.x += ofs.x;
    pos.y += ofs.y;
    pos.z += ofs.z;
    Set_02011f3c((s32 *)&dir, -sx, -sy, -sz);
    if (func_01ffe080(data_027e0070, &pos, &dir, 1, &hit, 0x14000) && hit.fc < 0xc8000) {
        c->f58 = hit.f20;
    }
    *out = pos;
    return TRUE;
}

#pragma thumb reset
