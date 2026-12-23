// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Entities/MissionEndMarker.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Model/Model.h"
#include "game/Entities/Entity.h"
#include "game/HUD/HudMinimap.h"
#include "game/HUD/MinimapItem.h"
#include "game/Items/Projectile.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Main/MainLoop.h"
#include "game/Menu/ScreenManager.h"
#include "game/Race/GameMode.h"
#include "game/Racer/Racer.h"
#include "game/Track/Track.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_vec.h"
#include "libs/NitroSDK/std/std_string.h"

typedef struct SVec_0201837c SVec_0201837c;

struct SVec_0201837c {
    s16 x, y, z;
};

extern "C" void _ZdlPv(void *p);

#pragma thumb on

s32 MissionEndMarker_dtor(u8 *p0) {
    *(u32 *)p0 = (u32)MissionEndMarker_vtable;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x40);
    if (t0 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x4))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x4));
    }
    *(u32 *)((u8 *)p0 + 0x40) = 0;
    MinimapItem_dtor(((u8 *)p0 + 0x50));
    Entity_dtorBase(p0);
    return (s32)p0;
}

s32 MissionEndMarker_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)MissionEndMarker_vtable;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x40);
    if (t0 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x4))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x4));
    }
    *(u32 *)((u8 *)p0 + 0x40) = 0;
    MinimapItem_dtor(((u8 *)p0 + 0x50));
    Entity_dtorBase(p0);
    _ZdlPv(p0);
    return (s32)p0;
}

BOOL MissionEndMarker_Init(MissionEndMarker *p) {
    NameHash h;
    char buf[0x40];
    Entity_Init((Entity *)p);
    STD_CopyString(buf, data_02104750);
    STD_ConcatenateString((s32)buf, ScreenManager_GetLanguageSuffix(gScreenManager));
    h.hash = NameHash_FromString(&h, (const s8 *)data_0210475c);
    Entity_LoadModel((UnkStruct_0200efb4 *)p, h, (s32)buf, 1);
    RenderList_Add((s32)gRenderList, (u8 *)p->base.model, 1);
    p->base.model->drawRange = 0x800;
    p->pulseAngle = 0;
    MinimapItem_Init((MinimapItem *)p->unk_50, 5, (s32)p, (s32)data_02104750);
    return TRUE;
}
#pragma thumb reset

static inline fx32 FxMul_0201837c(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

struct Vec_0201837c {
    fx32 x, y, z;
    Vec_0201837c() {}
    Vec_0201837c(fx32 ax, fx32 ay, fx32 az) : x(ax), y(ay), z(az) {}
    Vec_0201837c(const Vec_0201837c &o) : x(o.x), y(o.y), z(o.z) {}
    Vec_0201837c &operator=(const Vec_0201837c &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
    Vec_0201837c &operator+=(const Vec_0201837c &o)
    {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
    Vec_0201837c operator*(fx32 s) const
    {
        return Vec_0201837c(FxMul_0201837c(x, s), FxMul_0201837c(y, s), FxMul_0201837c(z, s));
    }
};

struct Tri_0201837c_MissionEndMarker_PostInit {
    Vec_0201837c pos;
    SVec_0201837c up;      /* 0x0c */
    SVec_0201837c fwd;     /* 0x12 */
    u8 pad18[0x20 - 0x18];
};

struct TriTbl_0201837c_MissionEndMarker_PostInit {
    Tri_0201837c_MissionEndMarker_PostInit *tris;
};

struct World_0201837c_MissionEndMarker_PostInit {
    u8 pad0[0x2658];
    TriTbl_0201837c_MissionEndMarker_PostInit *f2658;
};

struct Mtx_0201837c_MissionEndMarker_PostInit {
    Vec_0201837c r[3];
};

struct Obj_0201837c_MissionEndMarker_PostInit {
    u8 pad0[4];
    Vec_0201837c pos;     /* 0x04 */
    Mtx_0201837c_MissionEndMarker_PostInit mtx;     /* 0x10 */
    u8 pad34[0x50 - 0x34];
    u8 f50[0x68 - 0x50];  /* 0x50 */
    s32 f68;
    Vec_0201837c vel;     /* 0x6c */
    Vec_0201837c prev;    /* 0x78 */
};

static inline void S2V_0201837c(s32 *v, const s16 *s)
{
    v[0] = s[0];
    v[1] = s[1];
    v[2] = s[2];
}

static inline void SetV_0201837c(s32 *v, s32 x, s32 y, s32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void Scale_0201837c(Vec_0201837c *out, Vec_0201837c *a, fx32 k)
{
    SetV_0201837c((s32 *)out, FxMul_0201837c(a->x, k), FxMul_0201837c(a->y, k), FxMul_0201837c(a->z, k));
}

static inline void Cpy_0201837c(Vec_0201837c *d, const Vec_0201837c *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Ortho_0201837c(Mtx_0201837c_MissionEndMarker_PostInit *m, Vec_0201837c *a, Vec_0201837c *b, Vec_0201837c *t1, Vec_0201837c *t2)
{
    Cpy_0201837c(t1, (Vec_0201837c *)((u32)&m->r[1]));
    VEC_Normalize((const VecFx32 *)t1, (VecFx32 *)t1);
    *a = *t1;
    Cpy_0201837c(t2, (Vec_0201837c *)((u32)&m->r[2]));
    VEC_Normalize((const VecFx32 *)t2, (VecFx32 *)t2);
    *b = *t2;
    VEC_CrossProduct((const VecFx32 *)a, (const VecFx32 *)b, (VecFx32 *)&m->r[0]);
    VEC_Normalize((const VecFx32 *)&m->r[0], (VecFx32 *)&m->r[0]);
    VEC_CrossProduct((const VecFx32 *)&m->r[0], (const VecFx32 *)a, (VecFx32 *)&m->r[2]);
    VEC_Normalize((const VecFx32 *)&m->r[2], (VecFx32 *)&m->r[2]);
    m->r[1].x = a->x;
    m->r[1].y = a->y;
    m->r[1].z = a->z;
}

#pragma thumb on
BOOL MissionEndMarker_PostInit(Obj_0201837c_MissionEndMarker_PostInit *o)
{
    Vec_0201837c c;
    Vec_0201837c v1;
    Vec_0201837c v2;
    Vec_0201837c v3;
    Vec_0201837c d;
    Vec_0201837c n2;
    Vec_0201837c n1;
    Vec_0201837c b;
    Vec_0201837c a;

    o->f68 = Track_FindNearestPathNode((Track *)(*(World_0201837c_MissionEndMarker_PostInit * *)&gTrack), (Vec_020339e8 *)&o->pos);
    o->pos = (*(World_0201837c_MissionEndMarker_PostInit * *)&gTrack)->f2658->tris[o->f68].pos;
    S2V_0201837c((s32 *)&v1, (s16 *)&(*(World_0201837c_MissionEndMarker_PostInit * *)&gTrack)->f2658->tris[o->f68].fwd);
    o->mtx.r[0] = v1;
    S2V_0201837c((s32 *)&v2, (s16 *)&(*(World_0201837c_MissionEndMarker_PostInit * *)&gTrack)->f2658->tris[o->f68].up);
    o->mtx.r[1] = v2;
    S2V_0201837c((s32 *)&v3, (s16 *)&(*(World_0201837c_MissionEndMarker_PostInit * *)&gTrack)->f2658->tris[o->f68].up);
    o->vel = v3;
    Scale_0201837c(&d, &o->vel, kMissionEndMarkerTuning.to);
    o->pos += d;
    o->vel.x = FxMul_0201837c(o->vel.x, kMissionEndMarkerTuning.from);
    o->vel.y = FxMul_0201837c(o->vel.y, kMissionEndMarkerTuning.from);
    o->vel.z = FxMul_0201837c(o->vel.z, kMissionEndMarkerTuning.from);
    { Mtx_0201837c_MissionEndMarker_PostInit *m = &o->mtx; VEC_CrossProduct((const VecFx32 *)&m->r[0], (const VecFx32 *)((u32)&m->r[1]), (VecFx32 *)&c); }
    o->mtx.r[2] = c;
    Ortho_0201837c(&o->mtx, &a, &b, &n1, &n2);
    o->prev = o->pos;
    Minimap_AddItem((u8 *)gMinimap, o->f50);
    return TRUE;
}

void MissionEndMarker_Update(MissionEndMarker *p) {
    volatile VecFx32 v;
    fx32 s;
    p->pulseAngle += 500;
    s = FX_Mul(FX_SinCosTable_[((u16)(p->pulseAngle << 1) >> 4) * 2] + 0x1000, 0xc00) + 0x3800;
    v.x = s;
    v.y = s;
    v.z = s;
    p->base.scale.x = s;
    p->base.scale.y = s;
    p->base.scale.z = s;
}

void MissionEndMarker_GetTypeHash(u8 *p0, s32 p1) {
    u32 t0 = *(u32 *)((u8 *)&sMissionEndMarkerTypeHashGuard);
    if ((t0 & 1) == 0) {
        s32 t1 = NameHash_FromString(((u8 *)&sMissionEndMarkerTypeHash), (const s8 *)data_021046f8);
        *(u32 *)((u8 *)&sMissionEndMarkerTypeHash) = t1;
        u32 t2 = *(u32 *)((u8 *)&sMissionEndMarkerTypeHashGuard);
        *(u32 *)((u8 *)&sMissionEndMarkerTypeHashGuard) = (t2 | 1);
    }
    u32 t3 = *(u32 *)((u8 *)&sMissionEndMarkerTypeHash);
    *(u32 *)p0 = t3;
}

#pragma thumb reset

