// cc: dsi/1.2
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "base.h"

typedef struct Mtx33_01ffced8 Mtx33_01ffced8;

typedef s32 fx32;

struct Mtx33_01ffced8 { fx32 m[9]; };

/* The casts in the constructors keep the vector temporaries in memory. */
struct Vec_01ffced8 {
    fx32 x, y, z;
    Vec_01ffced8() {}
    Vec_01ffced8(fx32 ax, fx32 ay, fx32 az)
    {
        ((fx32 *)this)[0] = ax;
        ((fx32 *)this)[1] = ay;
        ((fx32 *)this)[2] = az;
    }
    Vec_01ffced8(const Vec_01ffced8 &o) : x(o.x), y(o.y), z(o.z) {}
    Vec_01ffced8 &operator=(const Vec_01ffced8 &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

typedef struct {
    Vec_01ffced8 pos;
    u8 padc[0x20 - 0xc];
} Node_01ffced8_Racer_UpdateFollowPath;

typedef struct { Node_01ffced8_Racer_UpdateFollowPath *nodes; } Path_01ffced8_Racer_UpdateFollowPath;
typedef struct { u8 pad0[0x2658]; Path_01ffced8_Racer_UpdateFollowPath *path; } World_01ffced8_Racer_UpdateFollowPath;

typedef struct {
    u8 pad0[4];
    Vec_01ffced8 pos;      /* 0x4 */
    Vec_01ffced8 right;    /* 0x10, first row of the rotation matrix */
    u8 pad1c[0x6b8 - 0x1c];
    fx32 f6b8;
    u8 pad6bc[0x8e0 - 0x6bc];
    s32 f8e0;
} Obj_01ffced8_Racer_UpdateFollowPath;

extern "C" {
extern World_01ffced8_Racer_UpdateFollowPath *gTrack;
extern const Mtx33_01ffced8 kMtx33Identity;
extern u32 data_01ffff34;
extern const fx32 sFollowTurnRate;
s32 Track_GetNextPathNode(World_01ffced8_Racer_UpdateFollowPath *w, s32 i);
void VEC_Normalize(const Vec_01ffced8 *a, Vec_01ffced8 *b);
fx32 VEC_DotProduct(const Vec_01ffced8 *a, const Vec_01ffced8 *b);
fx32 FX_Mul(fx32 a, fx32 b);
s64 FX_CosFx64c(fx32 x);
s64 FX_SinFx64c(fx32 x);
void MTX_RotY33_(Mtx33_01ffced8 *m, fx32 s, fx32 c);
void Racer_UpdateFollowPath(Obj_01ffced8_Racer_UpdateFollowPath *o, Vec_01ffced8 *out, Mtx33_01ffced8 *mtx);
}

static inline fx32 FxMul_01ffced8(fx32 a, fx32 b)
{
    return (fx32)(((s64)a * b + 0x800LL) >> 12);
}

static inline Vec_01ffced8 Sub_01ffced8(const Vec_01ffced8 &a, const Vec_01ffced8 &b)
{
    return Vec_01ffced8(a.x - b.x, a.y - b.y, a.z - b.z);
}

static inline Vec_01ffced8 Scale_01ffced8(const Vec_01ffced8 &a, fx32 s)
{
    return Vec_01ffced8(FxMul_01ffced8(a.x, s), FxMul_01ffced8(a.y, s), FxMul_01ffced8(a.z, s));
}

static inline Vec_01ffced8 Normalized_01ffced8(const Vec_01ffced8 &a)
{
    Vec_01ffced8 n(a);
    VEC_Normalize(&n, &n);
    return Vec_01ffced8(n);
}

void Racer_UpdateFollowPath(Obj_01ffced8_Racer_UpdateFollowPath *o, Vec_01ffced8 *out, Mtx33_01ffced8 *mtx)
{
    fx32 speed = o->f6b8;
    s32 idx = o->f8e0;
    s32 i;
    fx32 a;

    for (i = 0; i < 2; i++) {
        idx = Track_GetNextPathNode(gTrack, idx);
    }
    *out = Scale_01ffced8(Normalized_01ffced8(Sub_01ffced8(gTrack->path->nodes[idx].pos, o->pos)), speed);
    *mtx = kMtx33Identity;
    /* Expansion of a function-local `static const` with a run-time initialiser:
     * data_01ffff34 is its guard, sFollowTurnRate the variable. */
    if (!(data_01ffff34 & 1)) {
        *(fx32 *)&sFollowTurnRate = 0x400;
        data_01ffff34 |= 1;
    }
    a = FX_Mul(sFollowTurnRate, VEC_DotProduct(&Normalized_01ffced8(*out), &o->right));
    {
        fx32 c = (fx32)(FX_CosFx64c(a) >> 20);
        fx32 s = (fx32)(FX_SinFx64c(a) >> 20);
        MTX_RotY33_(mtx, s, c);
    }
    out->y = -0xa000;
}
