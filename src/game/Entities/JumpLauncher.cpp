// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Entities/JumpLauncher.h"
#include "engine/Core/NameHash.h"
#include "game/AI/AiController.h"
#include "game/Entities/Entity.h"
#include "game/Entities/EntityManager.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "game/Racer/Racer.h"
#include "game/Track/Track.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_vec.h"

typedef struct Hash_020179d8 Hash_020179d8;
typedef struct Hit_01ffe080_Track_Raycast Hit_01ffe080_Track_Raycast;
typedef struct Vec_01ffe080 Vec_01ffe080;
typedef struct World_01ffe080_Track_Raycast World_01ffe080_Track_Raycast;

struct Hash_020179d8 {
    u32 v;
};

extern "C" void _ZdlPv(void *p);

#pragma thumb on

s32 JumpLauncher_Init(u8 *p0) {
    ((s32 (*)(...))Entity_Init)();
    *(u32 *)((u8 *)p0 + 0x50) = -1;
    *(u32 *)((u8 *)p0 + 0x54) = 0;
    return 1;
}

#pragma thumb reset

/* read through an integer address: a plain [i] access is scheduled after the preceding stack stores */
#define SCALE_020177c0(i) (*(fx32 *)((u32)kJumpLauncherTuning + (i) * 4))

static inline fx32 FxMul_020177c0(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline void SetV_020177c0(s32 *v, s32 x, s32 y, s32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void FromS32_020177c0(s32 *v, s32 *s)
{
    v[0] = s[0];
    v[1] = s[1];
    v[2] = s[2];
}

static inline void FromS16_020177c0(s32 *v, s16 *s)
{
    v[0] = s[0];
    v[1] = s[1];
    v[2] = s[2];
}

static inline void Scale_020177c0(VecFx32 *out, VecFx32 *a, fx32 k)
{
    SetV_020177c0((s32 *)out, FxMul_020177c0(a->x, k), FxMul_020177c0(a->y, k), FxMul_020177c0(a->z, k));
}

static inline void AddV_020177c0(VecFx32 *out, VecFx32 *a, VecFx32 *b)
{
    SetV_020177c0((s32 *)out, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void SubV_020177c0(VecFx32 *out, VecFx32 *a, VecFx32 *b)
{
    SetV_020177c0((s32 *)out, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void CopyV_020177c0(VecFx32 *out, VecFx32 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

#pragma thumb on
BOOL JumpLauncher_PostInit(JumpLauncher *o)
{
    RayHit out;
    VecFx32 n;
    VecFx32 start;
    VecFx32 sc;
    VecFx32 neg;
    VecFx32 top;
    VecFx32 sc2;
    VecFx32 cpy;
    VecFx32 sub;
    VecFx32 dir;
    PathNode *t;
    PathNode *t2;

    o->pathNode = Track_FindNearestPathNode(gTrack, (Vec_020339e8 *)&o->base.position);
    o->segment = gTrack->path->nodes[o->pathNode].segment;
    if (o->pathNode >= 0) {
        FromS16_020177c0((s32 *)&n, gTrack->path->nodes[o->pathNode].up);
        CopyV_020177c0(&o->up, &n);
        SetV_020177c0((s32 *)&neg, -n.x, -n.y, -n.z);
        Scale_020177c0(&sc, &o->up, SCALE_020177c0(1));
        AddV_020177c0(&start, &o->base.position, &sc);
        if (Track_Raycast((World_01ffe080_Track_Raycast *)gTrack, (const Vec_01ffe080 *)&start, (const Vec_01ffe080 *)&neg, 1, (Hit_01ffe080_Track_Raycast *)&out, 0x1e000)) {
            CopyV_020177c0(&o->base.position, &out.pos);
        }
        Scale_020177c0(&sc2, &o->up, SCALE_020177c0(0));
        AddV_020177c0(&top, &o->base.position, &sc2);
        CopyV_020177c0(&o->rangePos, &top);
        o->pathNode = Track_GetPrevPathNode(gTrack, o->pathNode);
        o->pathNode = Track_GetPrevPathNode(gTrack, o->pathNode);
        t = &gTrack->path->nodes[o->pathNode];
        t2 = &gTrack->path->nodes[Track_GetNextPathNode(gTrack, o->pathNode)];
        SubV_020177c0(&sub, &t2->pos, &t->pos);
        CopyV_020177c0(&dir, &sub);
        VEC_Normalize(&dir, &dir);
        FromS32_020177c0((s32 *)&cpy, (s32 *)&dir);
        CopyV_020177c0(&o->direction, &cpy);
    }
    return TRUE;
}

void JumpLauncher_SetStringProperty(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = NameHash_FromString(((u8 *)p0 + 0x50), (const s8 *)p2);
    *(u32 *)((u8 *)p0 + 0x50) = t0;
}

void JumpLauncher_Draw(void) {
}

#pragma thumb reset

struct Vec_020179d8 {
    fx32 x;
    fx32 y;
    fx32 z;
    Vec_020179d8() {}
    Vec_020179d8(fx32 ax, fx32 ay, fx32 az) : x(ax), y(ay), z(az) {}
    Vec_020179d8 operator-(const Vec_020179d8 &o) const
    {
        return Vec_020179d8(x - o.x, y - o.y, z - o.z);
    }
};

struct Ent_020179d8_JumpLauncher_Update {
    Vec_020179d8 pos;
    u8 padc[0x1a - 0xc];
    u16 node : 5;
    u16 f1a_rest : 11;
    u8 pad1c[0x20 - 0x1c];
};

struct Racer_020179d8_JumpLauncher_Update {
    u32 f0;
    Vec_020179d8 pos;
    u8 pad10[0xb50 - 0x10];
    s32 node;
};

struct Target_020179d8_JumpLauncher_Update {
    u32 f0;
    Vec_020179d8 pos;
};

struct Obj_020179d8 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13();
    virtual void Kill(s32 a);
    Vec_020179d8 pos;
    u8 pad10[0x50 - 0x10];
    Hash_020179d8 f50;
    Target_020179d8_JumpLauncher_Update *target;
    s32 group;
    s32 node;
    Vec_020179d8 dir1;
    Vec_020179d8 dir2;
    Vec_020179d8 pos2;
};

#define MAX_020179d8(a, b) ((a) >= (b) ? (a) : (b))

static inline s32 Abs_020179d8(s32 x)
{
    return x < 0 ? -x : x;
}

static inline s32 Dist_020179d8(const Vec_020179d8 *a, const Vec_020179d8 *b)
{
    s32 dx = Abs_020179d8(((const int *)a)[0] - ((const int *)b)[0]);
    s32 dy = Abs_020179d8(((const int *)a)[1] - ((const int *)b)[1]);
    s32 dz = Abs_020179d8(((const int *)a)[2] - ((const int *)b)[2]);
    return MAX_020179d8(dx, MAX_020179d8(dy, dz));
}

static inline void Sub_020179d8(const Vec_020179d8 *a, const Vec_020179d8 *b, Vec_020179d8 *out)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

#pragma thumb on

void JumpLauncher_Update(Obj_020179d8 *o)
{
    s32 i;
    if (o->target == 0 && o->f50.v != 0xffffffff) {
        o->target = ((Target_020179d8_JumpLauncher_Update * (*)(void *, Hash_020179d8))EntityManager_FindById)(data_027e0060, o->f50);
        if (o->target == 0 || o->group == -1) {
            o->Kill(0);
            return;
        }
    }
    for (i = 0; i < gRace->racerCount; i++) {
        Racer_020179d8_JumpLauncher_Update *r = ((Racer_020179d8_JumpLauncher_Update * *)gRacers)[i];
        Ent_020179d8_JumpLauncher_Update *ents = (Ent_020179d8_JumpLauncher_Update *)gTrack->path->nodes;
        if (o->node == ents[r->node].node) {
            if (Dist_020179d8(&r->pos, &o->pos) < 0x1f4000) {
                Vec_020179d8 d = r->pos - ents[o->group].pos;
                if (VEC_DotProduct((const VecFx32 *)&d, (const VecFx32 *)&o->dir1) > 0) {
                    Vec_020179d8 d2 = ((Racer_020179d8_JumpLauncher_Update * *)gRacers)[i]->pos - o->pos2;
                    if (VEC_DotProduct((const VecFx32 *)&d2, (const VecFx32 *)&o->dir2) > 0) {
                        Racer_StartJump((Racer *)((Racer_020179d8_JumpLauncher_Update * *)gRacers)[i], (const VecFx32 *)&o->pos, (const VecFx32 *)&o->target->pos);
                    }
                }
            }
        }
    }
}

void JumpLauncher_GetTypeHash(NameHash *out) {
    if (!(sJumpLauncherTypeHashGuard & 1)) {
        sJumpLauncherTypeHash.hash = NameHash_FromString(&sJumpLauncherTypeHash, (const s8 *)data_02104344);
        sJumpLauncherTypeHashGuard |= 1;
    }
    *out = sJumpLauncherTypeHash;
}

s32 JumpLauncher_dtor(s32 p0) {
    ((s32 (*)(...))Entity_dtorBase)();
    return (s32)p0;
}

s32 JumpLauncher_deletingDtor(s32 p0) {
    ((s32 (*)(...))Entity_dtorBase)();
    _ZdlPv((void *)p0);
    return (s32)p0;
}

#pragma thumb reset

