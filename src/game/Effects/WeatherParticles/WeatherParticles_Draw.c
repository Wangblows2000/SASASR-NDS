#include <nitro/types.h>

typedef struct { s32 x, y, z; } Vec_0203bb9c;
typedef struct { s32 m[3][3]; } Mtx_0203bb9c;
typedef struct { u16 c[8]; } Cols_0203bb9c;
typedef struct { s16 x, y, z; } Part_0203bb9c;

typedef struct {
    u8 pad0[0x18];
    u32 f18;
    u32 f1c;
} Tex_0203bb9c;

typedef struct {
    u8 pad0[0x20];
    Tex_0203bb9c *f20;
    Part_0203bb9c p[64];
    s32 f1a4;
    s32 f1a8;
    s32 f1ac;
    s32 f1b0;
    s32 a1b4[8];
    s32 f1d4;
    u8 b1d8;
} Obj_0203bb9c;

typedef struct {
    u8 pad0[0x2c];
    s32 f2c;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3c;
    s32 f40;
} G11c_0203bb9c;

typedef struct {
    fx32 f0;
    fx32 f4;
    fx32 f8;
    fx32 fc;
    fx32 f10;
} Cam_0203bb9c;

typedef struct {
    u8 pad0[4];
    u32 f4;
} G98_0203bb9c;

typedef struct {
    u64 x;
    u64 mul;
    u64 add;
} Rand_0203bb9c;

extern s16 FX_SinCosTable_[];
extern Mtx_0203bb9c gCameraBasis;
extern G11c_0203bb9c data_027e011c;
extern u8 data_027e0124[];
extern u8 kMtx33Identity[];
extern Cam_0203bb9c kWeatherParticleParams;
extern u8 *gRenderList;
extern G98_0203bb9c *gDisplay;
extern Cols_0203bb9c kConfettiColours;
extern Rand_0203bb9c gRandom;

fx32 FX_Mul(fx32 a, fx32 b);
void MI_Copy36B(void *a, void *b);
void G3dState_Flush(void);
void NNS_G3dGeFlushBuffer(void);
fx32 VEC_Mag(const Vec_0203bb9c *v);
void VEC_Normalize(const Vec_0203bb9c *a, Vec_0203bb9c *b);

#pragma thumb on

#define FxMul_0203bb9c(a, b) ((fx32)(((u64)(s64)(a) * (u64)(s64)(b) + 0x800ULL) >> 12))

static inline void VecSet_0203bb9c(s32 *v, fx32 x, fx32 y, fx32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void Scale_0203bb9c(s32 *o, const Vec_0203bb9c *v, fx32 f)
{
    VecSet_0203bb9c(o, FxMul_0203bb9c(v->x, f), FxMul_0203bb9c(v->y, f), FxMul_0203bb9c(v->z, f));
}

static inline u32 Rand_0203bb9c_(Rand_0203bb9c *c, u32 max)
{
    c->x = c->mul * c->x + c->add;
    return (u32)(((c->x >> 32) * max) >> 32);
}

/* GX vertex-difference word; z is built first and the result goes out by pointer. */
static inline void PackDiff_0203bb9c(u32 *d, fx16 x, fx16 y, fx16 z)
{
    u32 v = (z & 0x3ff) << 20;
    *d = (u32)((x & 0x3ff) | ((y & 0x3ff) << 10)) | v;
}

/* Needed: keeps the "= 0" initialisers alive as separate live ranges, which
   puts the later values of those locals in the lowest spill slots. */
#pragma opt_dead_assignments off
void WeatherParticles_Draw(Obj_0203bb9c *o, s32 dt)
{
    s32 i;
    s32 size;
    fx32 ax, bx;
    u32 uvS, diff0, uvT, uvST, diff1, diff2;
    fx32 ux = 0, uy = 0, uz = 0, rx = 0, ry = 0, rz = 0;
    fx32 ay = 0, az = 0, by = 0, bz = 0;
    fx32 len;
    Mtx_0203bb9c m;
    Vec_0203bb9c d;
    Cols_0203bb9c cols;
    Vec_0203bb9c s;
    Vec_0203bb9c v4;
    Vec_0203bb9c v3;
    Vec_0203bb9c v2;
    Vec_0203bb9c v1;
    Vec_0203bb9c *p;
    fx32 f;

    o->f1d4 += dt * (o->b1d8 ? 0x12 : 0x29);
    if (o->b1d8) {
        o->f1b0 += dt * 0xcd;
        if (o->f1b0 > 0x6488) {
            o->f1b0 -= 0x6488;
        }
        for (i = 0; i < 8; i++) {
            s32 x;
            u16 idx;
            x = o->f1b0;
            x += i * 0xc91;
            idx = (u16)(((s64)x * 0x28be60db9391ULL + 0x80000000000ULL) >> 44);
            o->a1b4[i] = FX_Mul(FX_SinCosTable_[(idx >> 4) * 2], 0x148);
        }
    }
    m = gCameraBasis;
    ux = m.m[1][0];
    uy = m.m[1][1];
    uz = m.m[1][2];
    rx = m.m[0][0];
    ry = m.m[0][1];
    rz = m.m[0][2];
    VecSet_0203bb9c((s32 *)&s, 0x40000, 0x40000, 0x40000);
    data_027e011c.f38 = s.x >> 3;
    data_027e011c.f3c = s.y >> 3;
    data_027e011c.f40 = s.z >> 3;
    MI_Copy36B(kMtx33Identity, data_027e0124);
    f = kWeatherParticleParams.f4;
    Scale_0203bb9c((s32 *)&v1, (Vec_0203bb9c *)m.m[1], f);
    f = kWeatherParticleParams.f0;
    Scale_0203bb9c((s32 *)&v2, (Vec_0203bb9c *)m.m[2], f);
    p = (Vec_0203bb9c *)(gRenderList + 0x2038);
    VecSet_0203bb9c((s32 *)&v3, p->x + v2.x, p->y + v2.y, p->z + v2.z);
    VecSet_0203bb9c((s32 *)&v4, v3.x + v1.x, v3.y + v1.y, v3.z + v1.z);
    data_027e011c.f2c = v4.x >> 3;
    data_027e011c.f30 = v4.y >> 3;
    data_027e011c.f34 = v4.z >> 3;
    G3dState_Flush();
    NNS_G3dGeFlushBuffer();
    if (o->b1d8) {
        size = 0x10;
        *(vu32 *)0x040004a8 = (o->f20->f18 >> 3) | 0x58900000;
    } else {
        size = 0x20;
        *(vu32 *)0x040004a8 = (o->f20->f18 >> 3) | 0x59200000;
    }
    *(vu32 *)0x040004ac = o->f20->f1c >> 4;
    *(vu32 *)0x040004c0 = 0xffff;
    *(vu32 *)0x040004c4 = 0;
    {
        G98_0203bb9c *g = gDisplay;
        u32 c = g->f4 + 1;
        g->f4 = c;
        *(vu32 *)0x040004a4 = 0x1f80c0 | ((c % 63) << 24);
    }
    f = kWeatherParticleParams.f10;
    ax = FxMul_0203bb9c(ux, f);
    ay = FxMul_0203bb9c(uy, f);
    az = FxMul_0203bb9c(uz, f);
    f = kWeatherParticleParams.fc;
    bx = FxMul_0203bb9c(rx, f);
    by = FxMul_0203bb9c(ry, f);
    bz = FxMul_0203bb9c(rz, f);
    p = (Vec_0203bb9c *)(gRenderList + 0x2038);
    VecSet_0203bb9c((s32 *)&d, -o->f1a4 + p->x, -o->f1a8 + p->y, -o->f1ac + p->z);
    o->f1a4 = p->x;
    o->f1a8 = p->y;
    o->f1ac = p->z;
    len = VEC_Mag(&d);
    if (len) {
        fx32 sc;
        VEC_Normalize(&d, &d);
        sc = FX_Mul(len, kWeatherParticleParams.f8);
        d.x = FxMul_0203bb9c(d.x, sc);
        d.y = FxMul_0203bb9c(d.y, sc);
        d.z = FxMul_0203bb9c(d.z, sc);
        d.y = 0;
    }
    cols = kConfettiColours;
    *(vu32 *)0x04000500 = 1;
    uvS = (u32)(u16)(fx16)(size << 4);
    PackDiff_0203bb9c(&diff0, bx, by, bz);
    uvT = uvS << 16;
    for (i = 0; i < 64; i++) {
        s32 off;
        uvST = uvS | uvT;
        PackDiff_0203bb9c(&diff1, -ax, -ay, -az);
        PackDiff_0203bb9c(&diff2, -bx, -by, -bz);
        o->p[i].y -= (s16)o->f1d4;
        if (o->p[i].y < -0x1000) {
            o->p[i].y = Rand_0203bb9c_(&gRandom, 0x19a) + 0x1000;
            o->p[i].x = Rand_0203bb9c_(&gRandom, 0x2000) - 0x1000;
            o->p[i].z = Rand_0203bb9c_(&gRandom, 0x2000) - 0x1000;
        }
        o->p[i].x -= (s16)d.x;
        if (o->p[i].x > 0x1000) {
            o->p[i].x -= 0x2000;
        }
        if (o->p[i].x < -0x1000) {
            o->p[i].x += 0x2000;
        }
        o->p[i].z -= (s16)d.z;
        if (o->p[i].z > 0x1000) {
            o->p[i].z -= 0x2000;
        }
        if (o->p[i].z < -0x1000) {
            o->p[i].z += 0x2000;
        }
        off = 0;
        if (o->b1d8) {
            *(vu32 *)0x04000480 = cols.c[i & 7];
            off = o->a1b4[i & 7];
        }
        *(vu32 *)0x04000488 = 0;
        {
            fx16 z = off + o->p[i].z;
            fx16 x = off + o->p[i].x;
            *(vu32 *)0x0400048c = (u32)(u16)x | ((u32)(u16)o->p[i].y << 16);
            *(vu32 *)0x0400048c = (u32)(u16)z;
        }
        *(vu32 *)0x04000488 = uvS;
        *(vu32 *)0x040004a0 = diff0;
        *(vu32 *)0x04000488 = uvST;
        *(vu32 *)0x040004a0 = diff1;
        *(vu32 *)0x04000488 = uvT;
        *(vu32 *)0x040004a0 = diff2;
    }
    *(vu32 *)0x04000504 = 0;
    o->f1d4 = 0;
}

#pragma opt_dead_assignments reset
#pragma thumb reset
