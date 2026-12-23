// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Camera/Camera.h"
#include "engine/Graphics/Display.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Graphics/ScreenFade.h"
#include "engine/Movie/Movie.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Race/Race.h"
#include "game/Racer/Racer.h"
#include "game/Track/Track.h"
#include "game/Track/TrackTable.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_vec.h"

typedef struct Entry_020104f0 Entry_020104f0;
typedef struct G_0200ffa4 G_0200ffa4;
typedef struct Range_020104f0 Range_020104f0;
typedef struct View_020103c4 View_020103c4;

struct View_020103c4 {
    VecFx32 pos;
    VecFx32 at;
    s32 f18[4];
};

struct G_0200ffa4 {
    u8 pad0[0x2060];
    VecFx32 pos;
    VecFx32 at;
    VecFx32 up;
};

struct Range_020104f0 {
    s32 lo;
    s32 hi;
};

struct Entry_020104f0 {
    u8 pad0[0x18];
    s32 f18;
    s32 f1c;
    u8 pad20[8];
};

extern "C" void _ZdlPv(void *p);
extern "C" void *_Znwm(u32 size);

#pragma thumb on

void Fx_ctorRaw_Camera(u8 *p0, s32 p1) {
    *(u32 *)p0 = p1;
}

#pragma thumb reset

void Vec_ctor_Camera(void) {
}

#pragma thumb on

void Fx_ctor_Camera(void) {
}

void Fx_ctorValue_Camera(u8 *p0, s32 p1) {
    *(u32 *)p0 = p1;
}

static inline void ZeroVec(Vec_0200fdfc *s) {
    s->x = 0;
    s->y = 0;
    s->z = 0;
}

UnkStruct_0200fdfc *CameraManager_ctor(UnkStruct_0200fdfc *o) {
    s32 i;
    Base_0200fdfc *a;
    Q_0200fdfc *q;
    Base_0200fdfc *b;
    C_0200fdfc *c;
    CameraView *d;

    o->f20 = 7;
    o->f4c = 0xa000;
    o->f24 = 0;
    o->f28 = 0;
    o->f2c = 0;
    o->f30 = 0;
    o->f34 = 0x1000;
    o->f38 = 0;
    o->f3c = 0;
    o->f40 = 0;
    o->f44 = 0x1000;
    o->f48 = 0;
    o->f80 = 1;
    o->f84 = 0;
    o->f88 = 0;
    gScreenFade->enabled = 1;
    ScreenFade_SetLevel((u8 *)gScreenFade, 0x7fff, 0x1f);
    ScreenFade_FadeTo((u8 *)gScreenFade, 0x7fff, 0, 0x1000);
    for (i = 0; i < 7; i++) {
        ((void **)o)[i] = 0;
    }
    a = (Base_0200fdfc *)_Znwm(0xb4);
    if (a != NULL) {
        a = (Base_0200fdfc *)ChaseCamera_ctor((UnkStruct_020104f0_ChaseCamera_ctor *)a);
    }
    o->f0 = a;
    a->owner = o;
    q = (Q_0200fdfc *)_Znwm(0x60);
    if (q != NULL) {
        s32 t5[3];
        s32 t6[3];
        s32 t3[3];
        s32 t4[3];
        s32 t1[3];
        s32 t2[3];
        q->b.owner = 0;
        q->b.vt = PathCamera_vtable;
        ZeroVec(&q->v[0]);
        ZeroVec(&q->v[1]);
        ZeroVec(&q->v[2]);
        ZeroVec(&q->v[3]);
        ZeroVec(&q->v[4]);
        ZeroVec(&q->v[5]);
        ZeroVec((Vec_0200fdfc *)t1);
        ZeroVec((Vec_0200fdfc *)t2);
        ZeroVec((Vec_0200fdfc *)t3);
        ZeroVec((Vec_0200fdfc *)t4);
        ZeroVec((Vec_0200fdfc *)t5);
        ZeroVec((Vec_0200fdfc *)t6);
        q->f54 = 0;
        for (i = 0; i < 10; i++) {
            q->f54 = Track_GetPrevPathNode(gTrack, q->f54);
        }
        q->f50 = 0;
        q->f58 = 0;
    }
    o->f14 = q;
    q->b.owner = o;
    b = (Base_0200fdfc *)_Znwm(8);
    if (b != NULL) {
        b->owner = 0;
        b->vt = TopDownCamera_vtable;
    }
    o->f10 = b;
    b->owner = o;
    c = (C_0200fdfc *)_Znwm(0x48);
    if (c != NULL) {
        c->b.owner = 0;
        c->b.vt = OrbitCamera_vtable;
        c->f14 = 0x64000;
        c->f3c = 0x8000;
        c->f40 = 0xf000;
        c->f18 = 0xabcdef;
        c->f44 = 0;
    }
    o->f18 = c;
    c->b.owner = o;
    d = (CameraView *)_Znwm(0x28);
    if (d != NULL) {
        (*(Base_0200fdfc *)&d->eye).owner = 0;
        (*(Base_0200fdfc *)&d->eye).vt = TracksideCamera_vtable;
        (*(u8 *)&d->eye.z) = 1;
        d->up.x = 0;
        d->up.y = -1;
        d->up.z = 0;
        d->fov = 0;
    }
    o->f4 = d;
    (*(Base_0200fdfc *)&d->eye).owner = o;
    o->f1c = o->f0;
    return o;
}

void Fx_ctorCopy_Camera(u8 *p0, u8 *p1) {
    *(u32 *)p0 = *(u32 *)p1;
}

void **CameraManager_dtor(void **p)
{
    s32 i;
    for (i = 0; i < 7; i++)
        _ZdlPv(p[i]);
    return p;
}

struct Src_0200ffa4 {
    virtual void v0(VecFx32 *, VecFx32 *, VecFx32 *, fx32 *);
};

struct UnkStruct_0200ffa4_CameraManager_Update {
    u8 pad0[0x1c];
    Src_0200ffa4 *f1c;
    u8 pad20[8];
    VecFx32 pos;
    VecFx32 at;
    VecFx32 up;
    fx32 fov;
    VecFx32 dpos;
    VecFx32 dat;
    VecFx32 dup;
    fx32 dfov;
    s32 f78;
    s32 f7c;
    u8 f80;
    u8 pad81[3];
    fx32 f84;
    fx32 f88;
};

extern "C" {

static inline fx32 MulR(fx32 a, fx32 b) {
    return (fx32)(((s64)a * (u64)b + 0x800ULL) >> 12);
}

static inline fx32 Mul(fx32 a, fx32 b) {
    return (fx32)(((u64)(s64)a * (u64)(s64)b) >> 12);
}

static inline fx32 Spring(fx32 v, fx32 f) {
    v = FX_Mul(v, 0xf33);
    return v + f;
}

static inline void VecSub(const VecFx32 *a, const VecFx32 *b, VecFx32 *ab) {
    ab->x = a->x - b->x;
    ab->y = a->y - b->y;
    ab->z = a->z - b->z;
}

static inline void VecAdd(const VecFx32 *a, const VecFx32 *b, VecFx32 *ab) {
    ab->x = a->x + b->x;
    ab->y = a->y + b->y;
    ab->z = a->z + b->z;
}

static inline void VecScale(const VecFx32 *v, VecFx32 *out, fx32 s) {
    out->x = MulR(v->x, s);
    out->y = MulR(v->y, s);
    out->z = MulR(v->z, s);
}

static inline void Lerp(VecFx32 *a, const VecFx32 *b, fx32 t) {
    a->x = a->x + Mul(t, b->x - a->x);
    a->y = a->y + Mul(t, b->y - a->y);
    a->z = a->z + Mul(t, b->z - a->z);
}

void CameraManager_Update(UnkStruct_0200ffa4_CameraManager_Update *o) {
    fx32 t;
    VecFx32 *at;
    G_0200ffa4 *g;
    Display *cam;
    if (o->f80 != 0 && gScreenFade->isFading == 0 && gScreenFade->level == 0) {
        o->f80 = 0;
        gScreenFade->enabled = 1;
    }
    if (o->f84 > data_02103ff4.f8) {
        t = FX_Mul(((fx32 (*)(fx32, fx32))FX_Div)(o->f7c << 12, o->f78 << 12) - o->f84, 0xcd);
        o->f88 = Spring(o->f88, t);
        o->f88 = FX_Mul(o->f88, 0x59a);
        t = o->f84 = o->f84 + o->f88;
        o->f1c->v0(&o->pos, &o->at, &o->up, &o->fov);
        at = &o->at;
        VecSub(&o->at, &o->pos, &o->at);
        VEC_Normalize(at, at);
        VecScale(&o->at, &o->at, 0x64000);
        VecAdd(&o->at, &o->pos, &o->at);
        Lerp(&o->pos, &o->dpos, t);
        Lerp(&o->at, &o->dat, t);
        Lerp(&o->up, &o->dup, t);
        o->fov = FX_Mul(o->fov, 0x1000 - t);
        o->fov = o->fov + FX_Mul(o->dfov, t);
        if (o->f7c != 0) {
            o->f7c--;
        }
    } else {
        o->f1c->v0(&o->pos, &o->at, &o->up, &o->fov);
    }
    g = (G_0200ffa4 *)gRenderList;
    g->pos.x = o->pos.x;
    g->pos.y = o->pos.y;
    g->pos.z = o->pos.z;
    g->at.x = o->at.x;
    g->at.y = o->at.y;
    g->at.z = o->at.z;
    g->up.x = o->up.x;
    g->up.y = o->up.y;
    g->up.z = o->up.z;
    t = FX_Mul(o->fov, 0x47);
    cam = gDisplay;
    cam->fovy = t;
    Display_UpdateProjection(cam);
}
}

BOOL Fx_IsGreater_Camera(const s32 *a, const s32 *b)
{
    return *a > *b;
}

void Fx_Assign_Camera(u8 *p0, u8 *p1) {
    *(u32 *)p0 = *(u32 *)p1;
}

#pragma thumb reset

s32 Vec_Normalize_Camera(s32 p0) {
    VEC_Normalize((const VecFx32 *)p0, (VecFx32 *)p0);
    return (s32)p0;
}

VecFx32 *Vec_AddAssign_Camera(VecFx32 *a, const VecFx32 *b) {
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
    return a;
}

#pragma thumb on

s32 Fx_GetRaw_Camera(u8 *p0) {
    return *(u32 *)p0;
}

s32 Fx_MulAssignRaw_Camera(u8 *p0, s32 p1) {
    s32 t0 = FX_Mul(*(u32 *)p0, p1);
    *(u32 *)p0 = t0;
    return (s32)p0;
}

void Fx_AddAssign_Camera(u8 *p0, u8 *p1) {
    *(u32 *)p0 = (*(u32 *)p0 + *(u32 *)p1);
}

void Fx_Mul_Camera(u8 *p0, u8 *p1, u8 *p2) {
    s32 t0 = FX_Mul(*(u32 *)p1, *(u32 *)p2);
    *(u32 *)p0 = t0;
}

#pragma thumb reset

void Vec_Assign_Camera(VecFx32 *d, const VecFx32 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

#pragma thumb on

void SpringFx_GetValue(u8 *p0, u8 *p1) {
    *(u32 *)p0 = *(u32 *)p1;
}

void SpringFx_Update(u8 *p0, u8 *p1, u8 *p2, u8 *p3) {
    s32 t0 = ((s32 (*)(...))FX_Mul)((*(u32 *)p1 - *(u32 *)p0), *(u32 *)p2);
    s32 t1 = ((s32 (*)(...))FX_Mul)(*(u32 *)((u8 *)p0 + 0x4), (0x1000 - *(u32 *)p2), *(u32 *)p2);
    *(u32 *)((u8 *)p0 + 0x4) = (t1 + t0);
    s32 t2 = ((s32 (*)(...))FX_Mul)((t1 + t0), *(u32 *)p3);
    s32 t3 = *(u32 *)p0;
    *(u32 *)((u8 *)p0 + 0x4) = t2;
    *(u32 *)p0 = (t3 + t2);
}

void Fx_Sub_Camera(u8 *p0, u8 *p1, u8 *p2) {
    *(u32 *)p0 = (*(u32 *)p1 - *(u32 *)p2);
}

void Fx_Add_Camera(u8 *p0, u8 *p1, u8 *p2) {
    *(u32 *)p0 = (*(u32 *)p1 + *(u32 *)p2);
}

void Fx_MulConst_Camera(u8 *p0, u8 *p1, u8 *p2) {
    s32 t0 = FX_Mul(*(u32 *)p1, *(u32 *)p2);
    *(u32 *)p0 = t0;
}

s32 Fx_MulAssign_Camera(u8 *p0, u8 *p1) {
    s32 t0 = FX_Mul(*(u32 *)p0, *(u32 *)p1);
    *(u32 *)p0 = t0;
    return (s32)p0;
}

#pragma thumb reset

struct Cam_020103c4 {
    virtual void v0();
    virtual void v1();
    virtual void Activate();
};

struct Obj_020103c4_CameraManager_SetCamera {
    Cam_020103c4 *cams[7];
    Cam_020103c4 *cur;
    s32 curId;
    u8 pad24[4];
    View_020103c4 view;     /* 0x28 */
    View_020103c4 start;    /* 0x50 */
    s32 f78;
    s32 f7c;
    u8 pad80[4];
    s32 f84;
    s32 f88;
};

static inline fx32 Mul_020103c4(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800) >> 12);
}

static inline void VecSubEq_020103c4(VecFx32 *a, const VecFx32 *b)
{
    a->x -= b->x;
    a->y -= b->y;
    a->z -= b->z;
}

static inline void VecScale_020103c4(const VecFx32 *a, fx32 s, VecFx32 *out)
{
    out->x = Mul_020103c4(a->x, s);
    out->y = Mul_020103c4(a->y, s);
    out->z = Mul_020103c4(a->z, s);
}

static inline void VecAdd_020103c4(const VecFx32 *a, const VecFx32 *b, VecFx32 *out)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

#pragma thumb on

void CameraManager_SetCamera(Obj_020103c4_CameraManager_SetCamera *o, s32 id, s32 v)
{
    Cam_020103c4 *c;
    VecFx32 *d;

    if (o->curId == id) {
        return;
    }
    c = o->cams[id];
    if (c == 0) {
        return;
    }
    o->cur = c;
    c->Activate();
    o->curId = id;
    o->f78 = v;
    o->f7c = v;
    /* copy, then subtract in place: the dead stores vanish but fix the load order */
    d = &o->start.at;
    o->start.pos = o->view.pos;
    o->start.at = o->view.at;
    VecSubEq_020103c4(&o->start.at, &o->view.pos);
    VEC_Normalize(d, d);
    VecScale_020103c4(&o->start.at, 0x64000, &o->start.at);
    VecAdd_020103c4(&o->start.at, &o->view.pos, &o->start.at);
    o->start.f18[0] = o->view.f18[0];
    o->start.f18[1] = o->view.f18[1];
    o->start.f18[2] = o->view.f18[2];
    o->start.f18[3] = o->view.f18[3];
    if (o->f78) {
        o->f84 = 0x1000;
        o->f88 = 0;
    } else {
        o->f84 = 0;
        o->f88 = 0;
    }
}

void Camera_Reset(void) {
}

void SpringFx_Set(u8 *p0, u8 *p1, u8 *p2) {
    *(u32 *)p0 = *(u32 *)p1;
    *(u32 *)((u8 *)p0 + 0x4) = *(u32 *)p2;
}

void CameraManager_SetTarget(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x24) = p1;
}

s32 CameraManager_GetTrackSection(u8 *p0) {
    return ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)p0 + 0x1c) + 0x4))(*(u32 *)((u8 *)p0 + 0x1c), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)p0 + 0x1c) + 0x4));
}

s32 Camera_GetTrackSection(void) {
    return -1;
}

void CameraManager_ResetCurrent(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)p0 + 0x1c) + 0x8))(*(u32 *)((u8 *)p0 + 0x1c), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)p0 + 0x1c) + 0x8));
}

#pragma thumb reset

void Vec_ctorAll_Camera(u8 *p0, s32 p1) {
    *(u32 *)p0 = p1;
    *(u32 *)((u8 *)p0 + 0x4) = p1;
    *(u32 *)((u8 *)p0 + 0x8) = p1;
}

#pragma thumb on

void Fx_SetValue_Camera(u8 *p0, s32 p1) {
    *(u32 *)p0 = p1;
}

#pragma thumb reset

struct Vec_020104f0 {
    fx32 x;
    fx32 y;
    fx32 z;
    Vec_020104f0() {}
    Vec_020104f0(fx32 ax, fx32 ay, fx32 az) { x = ax; y = ay; z = az; }
    void operator=(const Vec_020104f0 &o) { x = o.x; y = o.y; z = o.z; }
};

struct Box_020104f0 {
    Vec_020104f0 a;
    Vec_020104f0 b;
    Box_020104f0() { a.x = 0; a.y = 0; a.z = 0; b.x = 0; b.y = 0; b.z = 0; }
};

struct UnkStruct_020104f0_ChaseCamera_ctor {
    void *vt;
    s32 owner;
    Box_020104f0 f8;
    Box_020104f0 f20;
    s32 f38[10];
    Range_020104f0 f60[8];
    s32 fa0;
    s32 fa4;
    s32 fa8;
    s32 fac;
    s32 fb0;
};

#pragma thumb on

/* Base constructor: its owner store decides the register of the shared zero. */
static inline void InitBase_020104f0(UnkStruct_020104f0_ChaseCamera_ctor *self)
{
    self->owner = 0;
    self->vt = ChaseCamera_vtable;
}

static inline void AddRange_020104f0(UnkStruct_020104f0_ChaseCamera_ctor *self, const Vec_020104f0 &v, s32 a, s32 b)
{
    TrackTable *c = gTrackTable;
    Entry_020104f0 *e = (Entry_020104f0 *)&c->infos.entries[c->current];
    if (e->f18 == a && e->f1c == b) {
        s32 r = Track_FindNearestPathNode(gTrack, (Vec_020339e8 *)&v);
        self->f60[self->fa0].lo = r - 3;
        self->f60[self->fa0].hi = r + 3;
        self->fa0++;
    }
}

UnkStruct_020104f0_ChaseCamera_ctor *ChaseCamera_ctor(UnkStruct_020104f0_ChaseCamera_ctor *self)
{
    InitBase_020104f0(self);
    self->fa8 = 0;
    self->fa4 = 0;
    self->fac = 0;
    self->fa0 = 0;
    self->f8 = Box_020104f0();
    self->f20 = Box_020104f0();
    self->f38[0] = 0;
    self->f38[1] = 0;
    self->f38[2] = 0;
    self->f38[3] = 0;
    self->f38[4] = 0;
    self->f38[5] = 0;
    self->f38[6] = 0;
    self->f38[7] = 0;
    self->f38[8] = 0;
    self->f38[9] = 0;
    AddRange_020104f0(self, Vec_020104f0(0xa000, (fx32)0xffff1000, 0x007c1000), 4, 2);
    AddRange_020104f0(self, Vec_020104f0((fx32)0xff672000, (fx32)0xffff0000, (fx32)0xff084000), 4, 2);
    AddRange_020104f0(self, Vec_020104f0((fx32)0xfece4000, 0x0057b000, 0x1b000), 4, 0);
    AddRange_020104f0(self, Vec_020104f0(0x00f68000, 0x00f2f000, (fx32)0xffff9000), 2, 2);
    AddRange_020104f0(self, Vec_020104f0(0x01a0b000, (fx32)0xffed1000, 0x022e9000), 2, 1);
    return self;
}

void SpringVec_ctor(u8 *p0, u8 *p1, u8 *p2) {
    *(u32 *)p0 = *(u32 *)p1;
    *(u32 *)((u8 *)p0 + 0x4) = *(u32 *)((u8 *)p1 + 0x4);
    *(u32 *)((u8 *)p0 + 0x8) = *(u32 *)((u8 *)p1 + 0x8);
    *(u32 *)((u8 *)p0 + 0xc) = *(u32 *)p2;
    *(u32 *)((u8 *)p0 + 0x10) = *(u32 *)((u8 *)p2 + 0x4);
    *(u32 *)((u8 *)p0 + 0x14) = *(u32 *)((u8 *)p2 + 0x8);
}

#pragma thumb reset

void Vec_ctorCopy_Camera(VecFx32 *d, const VecFx32 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

