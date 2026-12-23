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
extern G_02011f3c *gTrack;
extern Prm_02011f3c data_02103ff4;
extern u32 sPathCameraHeightGuard;
extern fx32 sPathCameraHeight;
s32 Track_GetNextPathNode(G_02011f3c *g, s32 idx);
s32 Track_GetPrevPathNode(G_02011f3c *g, s32 idx);
fx32 FX_Mul(fx32 a, fx32 b);
BOOL Track_Raycast(G_02011f3c *g, const Vec_02011f3c *a, const Vec_02011f3c *b, s32 f, Hit_02011f3c *hit, fx32 r);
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

extern "C" BOOL PathCamera_GetSplinePoint(Cam_02011f3c *c, s32 idx, s32 flag, Vec_02011f3c *out)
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

    if (!(sPathCameraHeightGuard & 1)) {
        sPathCameraHeight = 0x32000;
        sPathCameraHeightGuard |= 1;
    }
    i1 = Track_GetNextPathNode(gTrack, idx);
    i2 = Track_GetNextPathNode(gTrack, i1);
    i0 = Track_GetPrevPathNode(gTrack, idx);
    tab = gTrack->f2658->e;
    e0 = &tab[idx];
    v = e0->v;
    sx = v[0];
    sy = v[1];
    sz = v[2];
    e2 = &tab[i2];
    e1 = &tab[i1];
    ep = &tab[i0];
    t = c->f50;
    t2 = FX_Mul(t, t);
    h = FX_Mul(FX_Mul(t, 0x800), 0x1000 - t);
    a = FX_Mul(t, h);
    a3 = FX_Mul(a, 0x3000);
    b = a3 + t2;
    w0 = data_02103ff4.f38 - b;
    w2 = -a;
    pos.x = Sum_02011f3c(FX_Mul(wp = a - h, ep->x), FX_Mul(w0, e0->x), FX_Mul(b + h, e1->x), FX_Mul(w2, e2->x));
    pos.y = Sum_02011f3c(FX_Mul(wp, ep->y), FX_Mul(w0, e0->y), FX_Mul(b + h, e1->y), FX_Mul(w2, e2->y));
    pos.z = Sum_02011f3c(FX_Mul(wp, ep->z), FX_Mul(w0, e0->z), FX_Mul(b + h, e1->z), FX_Mul(w2, e2->z));
    k = sPathCameraHeight;
    ((s32 *)&ofs)[0] = FxMul_02011f3c(sx, k);
    ((s32 *)&ofs)[1] = FxMul_02011f3c(sy, k);
    ((s32 *)&ofs)[2] = FxMul_02011f3c(sz, k);
    pos.x += ofs.x;
    pos.y += ofs.y;
    pos.z += ofs.z;
    Set_02011f3c((s32 *)&dir, -sx, -sy, -sz);
    if (Track_Raycast(gTrack, &pos, &dir, 1, &hit, 0x14000) && hit.fc < 0xc8000) {
        c->f58 = hit.f20;
    }
    *out = pos;
    return TRUE;
}

#pragma thumb reset
