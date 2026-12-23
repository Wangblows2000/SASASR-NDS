// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "base.h"
#include "game/Camera/Camera.h"
#include "engine/Core/DebugMenu.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Input/Pad.h"
#include "engine/Math/Math.h"
#include "game/AI/AiController.h"
#include "game/Items/Pickup.h"
#include "game/Main/MainLoop.h"
#include "game/Menu/ScriptSystem.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "game/Racer/Racer.h"
#include "game/Track/Track.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_mtx33.h"
#include "libs/NitroSDK/fx/fx_vec.h"

typedef struct Cfg_020123cc Cfg_020123cc;
typedef struct Hit_01ffe080_Track_Raycast Hit_01ffe080_Track_Raycast;
typedef struct Mtx_020123cc Mtx_020123cc;
typedef struct Param_0201218c Param_0201218c;
typedef struct Prm_02011a5c Prm_02011a5c;
typedef struct Prm_02011f3c Prm_02011f3c;
typedef struct Prm_02012734 Prm_02012734;
typedef struct SVec_02011a5c SVec_02011a5c;
typedef struct SVec_02012734 SVec_02012734;
typedef struct UnkEnt_02012364 UnkEnt_02012364;
typedef struct UnkStruct_02011748_Glob UnkStruct_02011748_Glob;
typedef struct Vec_01ffe080 Vec_01ffe080;
typedef struct World_01ffe080_Track_Raycast World_01ffe080_Track_Raycast;

struct UnkEnt_02012364 {
    u8 pad0[0x18];
    s32 type;
    s32 sub;
    u8 pad20[0x28 - 0x20];
};

struct Mtx_020123cc {
    fx32 m[9];
};

struct Cfg_020123cc {
    u8 pad0[0x20];
    fx32 f20;
    fx32 f24;
    s32 f28;
};

struct Prm_02011f3c {
    u8 pad0[0x38];
    fx32 f38;
};

struct SVec_02011a5c { s16 v[3]; };

struct Prm_02011a5c {
    u8 pad0[0x3c];
    s32 f3c;
};

struct UnkStruct_02011748_Glob {
    u32 unk0;
    u32 unk4;
};

struct Param_0201218c {
    u8 pad0[0x30];
    fx32 f30;
    fx32 f34;
    u8 pad38[0x48 - 0x38];
    fx32 f48;
};

struct SVec_02012734 { s16 v[3]; };

struct Prm_02012734 {
    u8 pad0[0x14];
    fx32 f14;
    fx32 f18;
    fx32 f1c;
    u8 pad20[0x2c - 0x20];
    fx32 f2c;
};

#pragma thumb on

s32 CameraManager_GetTarget(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x24);
}

s32 Entity_GetRotation(s32 p0) {
    return (s32)((u8 *)p0 + 0x10);
}

s32 NameHash_IsNotEqual_Camera(u8 *p0, u8 *p1) {
    if (*(u32 *)p0 != *(u32 *)p1) {
        return 1;
    }
    return 0;
}

s32 NameHash_ctor_Camera(u8 *p0, const s8 *p1) {
    s32 t0 = NameHash_FromString(p0, p1);
    *(u32 *)p0 = t0;
    return (s32)p0;
}

#pragma thumb reset

struct UnkStruct_020114f0_Vec {
    fx32 x;
    fx32 y;
    fx32 z;
    UnkStruct_020114f0_Vec(fx32 x_, fx32 y_, fx32 z_) : x(x_), y(y_), z(z_) {}
};

extern "C" void Vec_Add_Camera(UnkStruct_020114f0_Vec *out, const UnkStruct_020114f0_Vec &a, const UnkStruct_020114f0_Vec &b) {
    *out = UnkStruct_020114f0_Vec(a.x + b.x, a.y + b.y, a.z + b.z);
}

#pragma thumb on

s32 Entity_GetPosition(s32 p0) {
    return (s32)((u8 *)p0 + 0x4);
}

#pragma thumb reset

struct UnkStruct_02011528_Vec {
    fx32 x;
    fx32 y;
    fx32 z;
    UnkStruct_02011528_Vec(fx32 x_, fx32 y_, fx32 z_) : x(x_), y(y_), z(z_) {}
};

static inline fx32 Mul_02011528(fx32 a, fx32 b) {
    return (fx32)(((s64)a * b + 0x800) >> 12);
}

extern "C" void Vec_Scale_Camera(UnkStruct_02011528_Vec *out, const UnkStruct_02011528_Vec &v, const fx32 &s) {
    *out = UnkStruct_02011528_Vec(Mul_02011528(v.x, s), Mul_02011528(v.y, s), Mul_02011528(v.z, s));
}

#pragma thumb on

s32 Mtx33_GetForward_Camera(s32 p0) {
    return (s32)((u8 *)p0 + 0x18);
}

s32 Mtx33_GetUp_Camera(s32 p0) {
    return (s32)((u8 *)p0 + 0xc);
}

#pragma thumb reset

/* paramclone of Racer_GetHealth (src/auto/Racer_GetHealth.c); immediates and relocations remapped. */

#pragma thumb on

s32 Racer_GetCharacter(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x83c);
}

s32 Racer_GetPathNode(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0xb50);
}

Blk_0201159c *Mtx33_ctorCopy_Camera(Blk_0201159c *d, const Blk_0201159c *s)
{
    *d = *s;
    return d;
}

s32 Vehicle_GetBodyRotation(s32 p0) {
    return (s32)((u8 *)p0 + 0xd8);
}

s32 Racer_GetVisualRotation(s32 p0) {
    return (s32)((u8 *)p0 + 0x9dc);
}

void Fx_SetRaw_Camera(u8 *p0, s32 p1) {
    *(u32 *)p0 = p1;
}

BOOL Racer_IsAllStarActive(u8 *p)
{
    return *(s32 *)(p + 0x958) > 0;
}

s32 Racer_GetTotalTurnRate(s32 p0) {
    return (*(u32 *)((u8 *)p0 + 0x8c8) + *(u32 *)((u8 *)p0 + 0x8cc));
}

void Racer_GetSpeed(u8 *p0, s32 p1) {
    *(u32 *)p0 = *(u32 *)((u8 *)p1 + 0x8c4);
}

#pragma thumb reset

s32 Vec_AsConstVecFx32_Camera(s32 p0) {
    return p0;
}

#pragma thumb on
void Fx_Sin_Camera(s32 *out, const s32 *ang)
{
    u16 idx = (u16)(((s64)*ang * 0x28be60db9391ULL + 0x80000000000ULL) >> 44);
    *out = FX_SinCosTable_[(idx >> 4) * 2];
}

s32 FX_SinIdx_Camera(s32 p0) {
    return *(s16 *)((u8 *)FX_SinCosTable_ + (((s32)(s32)p0 >> 4) << 2));
}

void Fx_Cos_Camera(s32 *out, const s32 *ang)
{
    u16 idx = (u16)(((s64)*ang * 0x28be60db9391ULL + 0x80000000000ULL) >> 44);
    *out = FX_SinCosTable_[(idx >> 4) * 2 + 1];
}

s32 FX_CosIdx_Camera(s32 p0) {
    return *(s16 *)((u8 *)FX_SinCosTable_ + (((((s32)(s32)p0 >> 4) << 1) + 0x1) << 1));
}

#pragma thumb reset

s32 Vec_AsVecFx32_Camera(s32 p0) {
    return p0;
}

/* paramclone of GameData_GetCurrentLicenseIndex (src/auto/GameData_GetCurrentLicenseIndex.c); immediates and relocations remapped. */

#pragma thumb on

s32 Racer_IsLookingBehind(s32 p0, s32 p1) {
    return *(u8 *)((u8 *)p0 + 0x866);
}

BOOL Racer_IsViewFlipped(u8 *p)
{
    return *(s32 *)(p + 0x954) > 0;
}

BOOL Fx_IsLess_Camera(const s32 *a, const s32 *b)
{
    return *a < *b;
}

void Fx_AddAngle_Camera(u8 *p0, s32 p1) {
    *(u32 *)p0 = (*(u32 *)p0 + (s32)p1);
}

BOOL Fx_IsAngleGreater_Camera(const s32 *a, const s32 *b)
{
    return *a > *b;
}

void Fx_SubAngle_Camera(u8 *p0, s32 p1) {
    *(u32 *)p0 = (*(u32 *)p0 - (s32)p1);
}

void Fx_Negate_Camera(u8 *p0, u8 *p1) {
    *(u32 *)p0 = -*(u32 *)p1;
}

s32 Racer_IsOnGround(s32 p0) {
    return *(u8 *)((u8 *)p0 + 0x120);
}

s32 Racer_IsSpunOut(s32 p0) {
    if (*(u32 *)((u8 *)p0 + 0x908) != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset

/* paramclone of GameData_GetCurrentLicenseIndex (src/auto/GameData_GetCurrentLicenseIndex.c); immediates and relocations remapped. */

#pragma thumb on

s32 Racer_UsesSurfaceGravity(s32 p0, s32 p1) {
    return *(u8 *)((u8 *)p0 + 0xb61);
}

BOOL Racer_IsStartingAllStar(u8 *p)
{
    BOOL r = TRUE;
    s32 v = *(s32 *)(*(u8 **)(p + 0x764) + 0x114);
    if (v != 1 && v != 2)
        r = FALSE;
    return r;
}

s32 Mtx33_GetRight_Camera(s32 p0) {
    return p0;
}

void Fx_AddRaw_Camera(u8 *p0, s32 p1) {
    *(u32 *)p0 = (*(u32 *)p0 + (s32)p1);
}

BOOL Racer_IsDriftingOrRecovering(Racer *s) {
    if (s->isDrifting != 0 || (*(UnkStruct_02011748_Glob *)&data_02103ff4).unk4 != s->postDriftBlend) {
        return TRUE;
    }
    return FALSE;
}

s32 Fx_IsNotEqual_Camera(u8 *p0, u8 *p1) {
    if (*(u32 *)p1 != *(u32 *)p0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset

BOOL Vec_IsNonZero_Camera(const VecFx32 *v) {
    return v->x != 0 || v->y != 0 || v->z != 0;
}

#pragma thumb on

s32 Racer_GetVelocity(s32 p0) {
    return (s32)((u8 *)p0 + 0xa60);
}

#pragma thumb reset

s32 Vec_Dot_Camera(s32 p0, s32 p1, s32 p2) {
    s32 t0 = VEC_DotProduct((const VecFx32 *)p0, (const VecFx32 *)p1);
    return t0;
}

void Vec_GetNormalized_Camera(VecFx32 *d, const VecFx32 *s)
{
    VecFx32 t;
    t.x = s->x;
    t.y = s->y;
    t.z = s->z;
    VEC_Normalize(&t, &t);
    d->x = t.x;
    d->y = t.y;
    d->z = t.z;
}

/* paramclone of GameData_GetCurrentLicenseIndex (src/auto/GameData_GetCurrentLicenseIndex.c); immediates and relocations remapped. */

#pragma thumb on

s32 Racer_IsReversing(s32 p0, s32 p1) {
    return *(u8 *)((u8 *)p0 + 0xa78);
}

#pragma thumb reset

static inline void VecSet(VecFx32 *d, s32 x, s32 y, s32 z)
{
    d->x = x;
    d->y = y;
    d->z = z;
}

void Vec_Negate_Camera(VecFx32 *d, const VecFx32 *s)
{
    VecSet(d, -s->x, -s->y, -s->z);
}

struct UnkStruct_0201182c_Vec {
    fx32 x;
    fx32 y;
    fx32 z;
    UnkStruct_0201182c_Vec(fx32 x_, fx32 y_, fx32 z_) : x(x_), y(y_), z(z_) {}
};

extern "C" void Vec_Sub_Camera(UnkStruct_0201182c_Vec *out, const UnkStruct_0201182c_Vec &a, const UnkStruct_0201182c_Vec &b) {
    *out = UnkStruct_0201182c_Vec(a.x - b.x, a.y - b.y, a.z - b.z);
}

#pragma thumb on

void CameraManager_GetEye(u8 *p0, u8 *p1) {
    *(u32 *)p0 = *(u32 *)((u8 *)p1 + 0x28);
    *(u32 *)((u8 *)p0 + 0x4) = *(u32 *)((u8 *)p1 + 0x2c);
    *(u32 *)((u8 *)p0 + 0x8) = *(u32 *)((u8 *)p1 + 0x30);
}

#pragma thumb reset

s32 Vec_GetLength_Camera(s32 p0, s32 p1, s32 p2) {
    s32 t0 = VEC_Mag((const VecFx32 *)p0);
    return t0;
}

#pragma thumb on
BOOL Racer_IsInAllStarTransition(u8 *p)
{
    BOOL r = TRUE;
    s32 v = *(s32 *)(*(u8 **)(p + 0x764) + 0x114);
    if (v != 0 && v != 3)
        r = FALSE;
    return !r;
}
#pragma thumb reset

/* paramclone of Racer_GetHealth (src/auto/Racer_GetHealth.c); immediates and relocations remapped. */

#pragma thumb on

s32 Racer_GetDriveState(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x814);
}

s32 Racer_GetInitialBoostTimer(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x920);
}

void SpringVec_Assign(Blk_020118b4 *d, const Blk_020118b4 *s)
{
    d->w[0] = s->w[0];
    d->w[1] = s->w[1];
    d->w[2] = s->w[2];
    d->w[3] = s->w[3];
    d->w[4] = s->w[4];
    d->w[5] = s->w[5];
}
#pragma thumb reset

static inline fx32 Mul_020118d0(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800) >> 12);
}

static inline void VecSet_020118d0(VecFx32 *v, fx32 x, fx32 y, fx32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void VecSub_020118d0(const VecFx32 *a, const VecFx32 *b, VecFx32 *out)
{
    VecSet_020118d0(out, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void VecAdd_020118d0(const VecFx32 *a, const VecFx32 *b, VecFx32 *out)
{
    VecSet_020118d0(out, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void VecScale_020118d0(const VecFx32 *a, fx32 s, VecFx32 *out)
{
    VecSet_020118d0(out, Mul_020118d0(a->x, s), Mul_020118d0(a->y, s), Mul_020118d0(a->z, s));
}

static inline void VecScale2_020118d0(const VecFx32 *a, fx32 s, VecFx32 *out)
{
    out->x = Mul_020118d0(a->x, s);
    out->y = Mul_020118d0(a->y, s);
    out->z = Mul_020118d0(a->z, s);
}

static inline void VecAdd2_020118d0(const VecFx32 *a, const VecFx32 *b, VecFx32 *out)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void VecCopy_020118d0(const VecFx32 *a, VecFx32 *b)
{
    b->x = a->x;
    b->y = a->y;
    b->z = a->z;
}

#pragma thumb on

void SpringVec_Update(SpringVec *o, const VecFx32 *tgt, const fx32 *k, fx32 *damp)
{
    VecFx32 d;
    VecFx32 c;
    VecFx32 b;
    VecFx32 a;
    fx32 dm;

    VecSub_020118d0(tgt, &o->value, (VecFx32 *)&d);
    VecScale_020118d0((VecFx32 *)&d, *k, (VecFx32 *)&a);
    VecScale_020118d0(&o->velocity, 0x1000 - *k, (VecFx32 *)&b);
    VecAdd_020118d0((VecFx32 *)&b, (VecFx32 *)&a, (VecFx32 *)&c);
    VecCopy_020118d0((VecFx32 *)&c, &o->velocity);
    dm = *damp;
    VecScale2_020118d0(&o->velocity, dm, &o->velocity);
    VecAdd2_020118d0(&o->value, &o->velocity, &o->value);
}

void SpringVec_GetValue(u8 *p0, u8 *p1) {
    *(u32 *)p0 = *(u32 *)p1;
    *(u32 *)((u8 *)p0 + 0x4) = *(u32 *)((u8 *)p1 + 0x4);
    *(u32 *)((u8 *)p0 + 0x8) = *(u32 *)((u8 *)p1 + 0x8);
}

void SpringVec_Set(u8 *p0, u8 *p1, u8 *p2) {
    *(u32 *)p0 = *(u32 *)p1;
    *(u32 *)((u8 *)p0 + 0x4) = *(u32 *)((u8 *)p1 + 0x4);
    *(u32 *)((u8 *)p0 + 0x8) = *(u32 *)((u8 *)p1 + 0x8);
    *(u32 *)((u8 *)p0 + 0xc) = *(u32 *)p2;
    *(u32 *)((u8 *)p0 + 0x10) = *(u32 *)((u8 *)p2 + 0x4);
    *(u32 *)((u8 *)p0 + 0x14) = *(u32 *)((u8 *)p2 + 0x8);
}

#pragma thumb reset

static inline fx32 FxMul_02011a5c(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

struct Vec_02011a5c {
    fx32 x, y, z;
    Vec_02011a5c() {}
    Vec_02011a5c(const Vec_02011a5c &o) : x(o.x), y(o.y), z(o.z) {}
    Vec_02011a5c &operator=(const Vec_02011a5c &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

static inline void Set_02011a5c(s32 *o, fx32 x, fx32 y, fx32 z)
{
    o[0] = x;
    o[1] = y;
    o[2] = z;
}

static inline void SetS_02011a5c(s32 *o, const SVec_02011a5c *v)
{
    o[0] = v->v[0];
    o[1] = v->v[1];
    o[2] = v->v[2];
}

static inline void Copy_02011a5c(s32 *o, const Vec_02011a5c *v)
{
    o[0] = v->x;
    o[1] = v->y;
    o[2] = v->z;
}

static inline void CopyC_02011a5c(s32 *o, const s32 *v)
{
    o[0] = v[0];
    o[1] = v[1];
    o[2] = v[2];
}

static inline void Scale_02011a5c(s32 *o, const Vec_02011a5c *v, fx32 s)
{
    fx32 rz = FxMul_02011a5c(v->z, s);
    fx32 ry = FxMul_02011a5c(v->y, s);
    fx32 rx = FxMul_02011a5c(v->x, s);
    o[0] = rx;
    o[1] = ry;
    o[2] = rz;
}

static inline void Add_02011a5c(s32 *o, const Vec_02011a5c *a, const Vec_02011a5c *b)
{
    fx32 rz = a->z + b->z;
    fx32 ry = a->y + b->y;
    fx32 rx = a->x + b->x;
    o[0] = rx;
    o[1] = ry;
    o[2] = rz;
}

static inline void Sub_02011a5c(s32 *o, const Vec_02011a5c *a, const Vec_02011a5c *b)
{
    fx32 rz = a->z - b->z;
    fx32 ry = a->y - b->y;
    fx32 rx = a->x - b->x;
    o[0] = rx;
    o[1] = ry;
    o[2] = rz;
}

struct Spring_02011a5c_PathCamera_Update {
    Vec_02011a5c pos;
    Vec_02011a5c vel;
};

static inline void Update_02011a5c(Spring_02011a5c_PathCamera_Update *s, const Vec_02011a5c *t, fx32 a)
{
    Vec_02011a5c d;
    Vec_02011a5c C;
    Vec_02011a5c B;
    Vec_02011a5c A;
    Sub_02011a5c((s32 *)&d, t, &s->pos);
    Scale_02011a5c((s32 *)&A, &d, a);
    Scale_02011a5c((s32 *)&B, &s->vel, 0x1000 - a);
    Add_02011a5c((s32 *)&C, &B, &A);
    s->vel = C;
    s->vel.x = FxMul_02011a5c(s->vel.x, 0x59a);
    s->vel.y = FxMul_02011a5c(s->vel.y, 0x59a);
    s->vel.z = FxMul_02011a5c(s->vel.z, 0x59a);
    s->pos.x += s->vel.x;
    s->pos.y += s->vel.y;
    s->pos.z += s->vel.z;
}

struct Cam_02011a5c_PathCamera_Update {
    u8 pad0[8];
    Spring_02011a5c_PathCamera_Update s2;
    Spring_02011a5c_PathCamera_Update s1;
    Spring_02011a5c_PathCamera_Update s0;
    s32 f50;
    s32 f54;
    u8 pad58[0x5c - 0x58];
    u8 f5c;
};

#pragma thumb on

void PathCamera_Update(Cam_02011a5c_PathCamera_Update *c, Vec_02011a5c *o0, Vec_02011a5c *o1, Vec_02011a5c *o2, fx32 *o3)
{
    Vec_02011a5c target;
    Vec_02011a5c up;
    Vec_02011a5c pos2;
    s32 idx;
    s32 i;

    c->f50 += 0x19a;
    if (c->f50 > (*(Prm_02011a5c *)&data_02103ff4).f3c) {
        c->f50 -= 0x1000;
        c->f54 = Track_GetNextPathNode(gTrack, c->f54);
    }
    if (PathCamera_GetSplinePoint((PathCamera *)c, c->f54, 1, (Vec_02011f3c *)&target)) {
        Vec_02011a5c t;
        SetS_02011a5c((s32 *)&t, &(*(SVec_02011a5c *)&gTrack->path->nodes[c->f54].up));
        up = t;
    } else {
        Vec_02011a5c t;
        Set_02011a5c((s32 *)&t, 0, 0x1000, 0);
        up = t;
    }
    idx = c->f54;
    for (i = 0; i < 3; i++) {
        idx = Track_GetNextPathNode(gTrack, idx);
    }
    PathCamera_GetSplinePoint((PathCamera *)c, idx, 0, (Vec_02011f3c *)&pos2);
    if (c->f5c) {
        Vec_02011a5c p0, z0, p1, z1, p2, z2;
        CopyC_02011a5c((s32 *)&p0, (const s32 *)&target);
        c->s0.pos = p0;
        Set_02011a5c((s32 *)&z0, 0, 0, 0);
        c->s0.vel = z0;
        CopyC_02011a5c((s32 *)&p1, (const s32 *)&pos2);
        c->s1.pos = p1;
        Set_02011a5c((s32 *)&z1, 0, 0, 0);
        c->s1.vel = z1;
        Set_02011a5c((s32 *)&z2, 0, 0, 0);
        CopyC_02011a5c((s32 *)&p2, (const s32 *)&up);
        c->s2.pos = p2;
        c->s2.vel = z2;
    } else {
        Update_02011a5c(&c->s0, &target, 0x200);
        Update_02011a5c(&c->s1, &pos2, 0x200);
        Update_02011a5c(&c->s2, &up, 0x133);
    }
    {
        Vec_02011a5c t0, t1, t2;
        Copy_02011a5c((s32 *)&t0, &c->s0.pos);
        *o0 = t0;
        Copy_02011a5c((s32 *)&t1, &c->s1.pos);
        *o1 = t1;
        Copy_02011a5c((s32 *)&t2, &c->s2.pos);
        *o2 = t2;
    }
    c->f5c = 0;
    *o3 = 0x14000;
}

#pragma thumb reset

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

extern "C" BOOL PathCamera_GetSplinePoint(PathCamera *c, s32 idx, s32 flag, Vec_02011f3c *out)
{
    RayHit hit;
    Vec_02011f3c pos;
    Vec_02011f3c ofs;
    Vec_02011f3c dir;
    PathNode *tab;
    PathNode *e2;
    s32 i2;
    PathNode *e0;
    fx32 h;
    PathNode *ep;
    s32 i1;
    fx32 b;
    s64 k;
    s32 sx;
    fx32 t;
    PathNode *e1;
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
    tab = gTrack->path->nodes;
    e0 = &tab[idx];
    v = e0->up;
    sx = v[0];
    sy = v[1];
    sz = v[2];
    e2 = &tab[i2];
    e1 = &tab[i1];
    ep = &tab[i0];
    t = c->t;
    t2 = FX_Mul(t, t);
    h = FX_Mul(FX_Mul(t, 0x800), 0x1000 - t);
    a = FX_Mul(t, h);
    a3 = FX_Mul(a, 0x3000);
    b = a3 + t2;
    w0 = (*(Prm_02011f3c *)&data_02103ff4).f38 - b;
    w2 = -a;
    pos.x = Sum_02011f3c(FX_Mul(wp = a - h, ep->pos.x), FX_Mul(w0, e0->pos.x), FX_Mul(b + h, e1->pos.x), FX_Mul(w2, e2->pos.x));
    pos.y = Sum_02011f3c(FX_Mul(wp, ep->pos.y), FX_Mul(w0, e0->pos.y), FX_Mul(b + h, e1->pos.y), FX_Mul(w2, e2->pos.y));
    pos.z = Sum_02011f3c(FX_Mul(wp, ep->pos.z), FX_Mul(w0, e0->pos.z), FX_Mul(b + h, e1->pos.z), FX_Mul(w2, e2->pos.z));
    k = sPathCameraHeight;
    ((s32 *)&ofs)[0] = FxMul_02011f3c(sx, k);
    ((s32 *)&ofs)[1] = FxMul_02011f3c(sy, k);
    ((s32 *)&ofs)[2] = FxMul_02011f3c(sz, k);
    pos.x += ofs.x;
    pos.y += ofs.y;
    pos.z += ofs.z;
    Set_02011f3c((s32 *)&dir, -sx, -sy, -sz);
    if (Track_Raycast((World_01ffe080_Track_Raycast *)gTrack, (const Vec_01ffe080 *)&pos, (const Vec_01ffe080 *)&dir, 1, (Hit_01ffe080_Track_Raycast *)&hit, 0x14000) && hit.dist < 0xc8000) {
        c->trackSection = hit.section;
    }
    *out = pos;
    return TRUE;
}

#pragma thumb reset

static inline fx32 FxMul_0201218c(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

#pragma thumb on

static inline void Scale_0201218c(s32 *out, const Vec_0201218c *v, fx32 s)
{
    fx32 z = FxMul_0201218c(v->z, s);
    fx32 y = FxMul_0201218c(v->y, s);
    fx32 x = FxMul_0201218c(v->x, s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Add_0201218c(s32 *out, const Vec_0201218c *a, const Vec_0201218c *b)
{
    fx32 z = a->z + b->z;
    fx32 y = a->y + b->y;
    fx32 x = a->x + b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

void TopDownCamera_Update(UnkStruct_0201218c *self, Vec_0201218c *eye, Vec_0201218c *at, Vec_0201218c *dir, fx32 *out)
{
    Cam_0201218c *cam = self->f4->f24;
    Mtx_0201218c m = cam->mtx;
    Vec_0201218c up;
    Vec_0201218c t2;
    Vec_0201218c t1;
    Vec_0201218c back;
    Vec_0201218c t3;
    Vec_0201218c fwd;

    *dir = m.r[2];
    {
        const Mtx_0201218c *mp = &cam->mtx;
        const Vec_0201218c *row = &mp->r[1];
        Scale_0201218c((s32 *)&up, row, (*(Param_0201218c *)&data_02103ff4).f34);
    }
    Scale_0201218c((s32 *)&back, dir, (*(Param_0201218c *)&data_02103ff4).f30);
    Add_0201218c((s32 *)&t1, &cam->pos, &up);
    Add_0201218c((s32 *)&t2, &t1, &back);
    *eye = t2;
    Scale_0201218c((s32 *)&fwd, dir, (*(Param_0201218c *)&data_02103ff4).f48);
    Add_0201218c((s32 *)&t3, &cam->pos, &fwd);
    *at = t3;
    *out = 0x1e000;
}

#pragma thumb reset

static inline UnkEnt_02012364 *CurEnt(void)
{
    return (UnkEnt_02012364 *)&gTrackTable->infos.entries[gTrackTable->current];
}

#pragma thumb on
void OrbitCamera_StartIntro(OrbitCamera *p)
{
    p->isSweeping = 1;
    p->distance = 0xF0000;
    p->pitch = 0xFA00;
    p->yaw = 0xFFFF;
    p->yawSpeed = 0;
    p->pitchSpeed = 0;
    {
        UnkEnt_02012364 *e = CurEnt();
        if (e->type == 4 && e->sub == 0)
            p->isNarrow = 1;
    }
    {
        UnkEnt_02012364 *e = CurEnt();
        if (e->type == 3 && e->sub == 2)
            p->isNarrow = 1;
    }
}

struct Hash_020123cc_OrbitCamera_Update;

struct Hash_020123cc_OrbitCamera_Update {
    u32 v;
    Hash_020123cc_OrbitCamera_Update() {}
    Hash_020123cc_OrbitCamera_Update(const char *s) { v = NameHash_FromString(this, (const s8 *)s); }
    Hash_020123cc_OrbitCamera_Update(const Hash_020123cc_OrbitCamera_Update &o) : v(o.v) {}
    bool operator==(const Hash_020123cc_OrbitCamera_Update &o) const { return v == o.v; }
};

struct Tgt_020123cc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void GetTypeHash();
    Hash_020123cc_OrbitCamera_Update v4() { Hash_020123cc_OrbitCamera_Update r; ((void (*)(Hash_020123cc_OrbitCamera_Update *, void *))(*(void ***)this)[4])(&r, this); return r; }
    VecFx32 pos;
    Mtx_020123cc rot;
    u8 pad34[0xa4];
    Mtx_020123cc rot2;
    u8 padfc[0xb5c - 0xfc];
    s32 fb5c;
};

typedef struct {
    u8 pad0[0x24];
    Tgt_020123cc *f24;
} Mgr_020123cc_OrbitCamera_Update;

struct UnkStruct_020123cc_OrbitCamera_Update {
    void *vt;
    Mgr_020123cc_OrbitCamera_Update *owner;
    u8 f8;
    u8 pad9[3];
    s32 fc;
    s32 f10;
    fx32 f14;
    Mtx_020123cc rot;
    s32 f3c;
    s32 f40;
    u8 f44;
};

extern "C" {

static inline BOOL HeldA(void) {
    Pad *p = gPad;
    if (((s32 (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu) == 0) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
    } else {
        return FALSE;
    }
    if (p->up != 0) return TRUE;
    return FALSE;
}

static inline BOOL HeldB(void) {
    Pad *p = gPad;
    if (((s32 (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu) == 0) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
    } else {
        return FALSE;
    }
    if (p->down != 0) return TRUE;
    return FALSE;
}

static inline s32 StickX(void) {
    Pad *p = gPad;
    if (((s32 (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu) == 0) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
    } else {
        return -1;
    }
    return p->touchX;
}

static inline s32 StickY(void) {
    Pad *p = gPad;
    if (((s32 (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu) == 0) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
    } else {
        return -1;
    }
    return p->touchY;
}

static inline void GetRow1(const Mtx_020123cc *m, VecFx32 *v) {
    const VecFx32 *r = (const VecFx32 *)&m->m[3];
    v->x = r->x;
    v->y = r->y;
    v->z = r->z;
}

static inline fx32 MulR(fx32 a, fx32 b) {
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline void SetV(s32 *v, s32 x, s32 y, s32 z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void VecAdd(const VecFx32 *a, const VecFx32 *b, VecFx32 *ab) {
    SetV((s32 *)ab, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void VecScale(const VecFx32 *v, VecFx32 *out, fx32 s) {
    SetV((s32 *)out, MulR(v->x, s), MulR(v->y, s), MulR(v->z, s));
}

void OrbitCamera_Update(UnkStruct_020123cc_OrbitCamera_Update *o, VecFx32 *pos, VecFx32 *at, VecFx32 *up, fx32 *fov) {
    Mtx_020123cc tmp;
    Mtx_020123cc m1;
    Mtx_020123cc m2;
    Mtx_020123cc m3;
    VecFx32 v;
    fx32 q1[3];
    fx32 q2[3];
    fx32 a[3];
    Tgt_020123cc *tgt;
    bool flag;
    s32 dx;
    s32 dy;
    s32 idx;
    fx32 sc;

    tgt = o->owner->f24;
    tmp = tgt->rot;
    if (tgt->v4() == Hash_020123cc_OrbitCamera_Update(data_021040cc)) {
        tmp = tgt->rot2;
    }
    if (o->rot.m[0] == 0xabcdef) {
        o->rot = tmp;
    } else {
        Mtx33_Lerp((const Mtx_01ffe95c *)&tmp, (const Mtx_01ffe95c *)&o->rot, 0xe66, (Mtx_01ffe95c *)&o->rot);
    }
    GetRow1(&o->rot, up);
    flag = false;
    if (o->f8 != 0) {
        o->f14 -= 0x19a;
        dx = o->fc;
        dy = o->f10;
        if (o->f3c <= 0xbb80) {
            o->fc = dx + 3;
            if (dy < flag - 1) {
                o->f10 = dy + 1;
            }
        } else {
            if (dx > -500) {
                o->fc = dx - 3;
            }
            if (o->f10 > -15) {
                o->f10 = o->f10 - 1;
            }
        }
        if (*(s32 *)((u8 *)tgt + 0xb5c) > (*(Cfg_020123cc *)&data_02103ff4).f28) {
            flag = true;
        }
    } else {
        if (HeldA()) {
            o->f14 -= 0x1000;
        }
        if (HeldB()) {
            o->f14 += 0x1000;
        }
        if (o->f14 < (*(Cfg_020123cc *)&data_02103ff4).f24) {
            o->f14 = 0x78000;
        }
        dx = StickX();
        dy = StickY();
        if (dx >= 0) {
            dx -= 0x80;
        } else {
            dx = 0;
        }
        if (dy >= 0) {
            dy -= 0x60;
        } else {
            dy = 0;
        }
        dx <<= 1;
        dy <<= 1;
    }
    o->f3c += dx;
    o->f40 += dy;
    if (o->f8 != 0 && o->f3c <= 0x8000) {
        o->f3c = 0x8000;
        o->f8 = 0;
    }
    o->f3c = (u16)o->f3c;
    o->f40 = (u16)o->f40;
    idx = (u16)o->f3c;
    if (flag) {
        idx = (u16)(0x10000 - o->f3c);
    }
    MTX_RotY33_((fx32 *)&m1, FX_SinCosTable_[(idx >> 4) << 1], FX_SinCosTable_[(u32)(((idx >> 4) << 1) + 1)]);
    MTX_RotX33_((u8 *)&m2, FX_SinCosTable_[(o->f40 >> 4) << 1], FX_SinCosTable_[(u32)(((o->f40 >> 4) << 1) + 1)]);
    Mtx33_Mul((const Mtx33_01ffeb98 *)&m2, (const Mtx33_01ffeb98 *)&m1, (Mtx33_01ffeb98 *)&m3);
    SetV((s32 *)&v, 0, 0, o->f14);
    MTX_MultVec33(&v, (const fx32 *)&m3, &v);
    if (o->f44 != 0) {
        v.x = v.x / 2;
    }
    MTX_MultVec33(&v, (const fx32 *)&o->rot, &v);
    VecAdd(&tgt->pos, &v, (VecFx32 *)q1);
    *pos = *(VecFx32 *)q1;
    sc = (*(Cfg_020123cc *)&data_02103ff4).f20;
    VecScale(up, (VecFx32 *)a, sc);
    VecAdd(&tgt->pos, (VecFx32 *)a, (VecFx32 *)q2);
    *at = *(VecFx32 *)q2;
    *fov = 0x14000;
}
}

#pragma thumb reset

static inline fx32 FxMul_02012734(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline void Set_02012734(s32 *o, fx32 x, fx32 y, fx32 z)
{
    o[0] = x;
    o[1] = y;
    o[2] = z;
}

static inline void Scale_02012734(s32 *o, const VecFx32 *v, fx32 s)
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

static inline void Add_02012734(s32 *o, const VecFx32 *a, const VecFx32 *b)
{
    fx32 rz = a->z + b->z;
    fx32 ry = a->y + b->y;
    fx32 rx = a->x + b->x;
    o[0] = rx;
    o[1] = ry;
    o[2] = rz;
}

static inline void Sub_02012734(s32 *o, const VecFx32 *a, const VecFx32 *b)
{
    fx32 rz = a->z - b->z;
    fx32 ry = a->y - b->y;
    fx32 rx = a->x - b->x;
    o[0] = rx;
    o[1] = ry;
    o[2] = rz;
}

static inline void AddTo_02012734(VecFx32 *v, const VecFx32 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

static inline u32 Rand_02012734f(Random *c, u32 max)
{
    c->x = c->mul * c->x + c->add;
    if (max == 0) {
        return (u32)(c->x >> 32);
    }
    return (u32)(((c->x >> 32) * max) >> 32);
}

static inline void Normalize_02012734(VecFx32 *out, const VecFx32 *in)
{
    VecFx32 t;
    t = *in;
    VEC_Normalize(&t, &t);
    *out = t;
}

#pragma thumb on

void TracksideCamera_Update(Obj_02012734 *o, VecFx32 *outA, VecFx32 *pos, VecFx32 *outC, fx32 *outD)
{
    VecFx32 tgt;
    RayHit hit;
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
            Race *g;
            o->f10 = Rand_02012734f(&gRandom, 0x78) + 0xb4;
            o->f14 = 0;
            g = gRace;
            if (g->tourPointCount > 1) {
                s32 i = o->f1c;
                BOOL found = FALSE;
                do {
                    i++;
                    if (i >= g->cameraPointCount) {
                        i = 0;
                    }
                    if (g->cameraPoints[i].isTourCamera) {
                        found = TRUE;
                    }
                } while (!found);
                o->fc = Track_FindNearestPathNode(gTrack, (Vec_020339e8 *)&g->cameraPoints[i]);
                o->fc = Track_GetNextPathNode(gTrack, o->fc);
                o->fc = Track_GetNextPathNode(gTrack, o->fc);
                o->fc = Track_GetNextPathNode(gTrack, o->fc);
            } else {
                o->fc = 0;
            }
        }
        {
            s32 next = Track_GetNextPathNode(gTrack, o->fc);
            VecFx32 d;
            VecFx32 ds;
            VecFx32 ss;
            VecFx32 dir;
            *pos = gTrack->path->nodes[o->fc].pos;
            Sub_02012734((s32 *)&d, &gTrack->path->nodes[next].pos, pos);
            Normalize_02012734(&dir, &d);
            Scale_02012734((s32 *)&ds, &dir, o->f14);
            AddTo_02012734(pos, &ds);
            ScaleS_02012734((s32 *)&ss, &(*(SVec_02012734 *)&gTrack->path->nodes[o->fc].up), (*(Prm_02012734 *)&data_02103ff4).f1c);
            AddTo_02012734(pos, &ss);
            o->f14 += 0x2000;
            cur = o->fc;
        }
    } else {
        VecFx32 es;
        Racer_02012734 *r = o->f4->f24;
        cur = r->fb50;
        *pos = r->f4;
        {
            const Mtx_02012734 *mp = &o->f4->f24->mtx;
            const VecFx32 *row = &mp->r[1];
            Scale_02012734((s32 *)&es, row, (*(Prm_02012734 *)&data_02103ff4).f18);
        }
        AddTo_02012734(pos, &es);
    }
    {
        VecFx32 cs;
        ScaleS_02012734((s32 *)&cs, &(*(SVec_02012734 *)&gTrack->path->nodes[cur].up), (*(Prm_02012734 *)&data_02103ff4).f14);
        Add_02012734((s32 *)&tgt, &gTrack->path->nodes[cur].pos, &cs);
    }
    VecFx32 neg;
    {
        const SVec_02012734 *sv = &(*(SVec_02012734 *)&gTrack->path->nodes[cur].up);
        Set_02012734((s32 *)&neg, -sv->v[0], -sv->v[1], -sv->v[2]);
    }
    if (Track_Raycast((World_01ffe080_Track_Raycast *)gTrack, (const Vec_01ffe080 *)&tgt, (const Vec_01ffe080 *)&neg, 1, (Hit_01ffe080_Track_Raycast *)&hit, 0x14000)) {
        o->f18 = hit.section;
    }
    if (cur < 0) {
        return;
    }
    k = TracksideCamera_FindNearest(o, cur, o->f9);
    if (k < 0) {
        return;
    }
    o->f1c = k;
    *outA = gRace->cameraPoints[k].position;
    *outD = 0x17000;
    if (!o->f9) {
        *outD -= FX_Mul(VEC_Distance(outA, pos), 0x52);
        if (*outD < (*(Prm_02012734 *)&data_02103ff4).f2c) {
            *outD = 0xa000;
        }
    }
    {
        fx32 t = FX_Mul(*outD - o->f20, 0xcd);
        fx32 u = FX_Mul(o->f24, 0xf33);
        u += t;
        o->f24 = u;
        o->f24 = FX_Mul(o->f24, 0x666);
        o->f20 += o->f24;
        *outD = o->f20;
    }
    VecFx32 up;
    Set_02012734((s32 *)&up, 0, 0x1000, 0);
    *outC = up;
}

#pragma thumb reset

