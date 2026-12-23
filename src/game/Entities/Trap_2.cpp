// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "base.h"
#include "game/Entities/Trap.h"
#include "engine/Core/NameHash.h"
#include "engine/Math/Math.h"
#include "engine/Model/AnimPlayer.h"
#include "engine/Model/Model.h"
#include "game/AI/AiController.h"
#include "game/Audio/AudioManager.h"
#include "game/Entities/Entity.h"
#include "game/Items/Pickup.h"
#include "game/Items/Projectile.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Race/GameMode.h"
#include "game/Racer/Racer.h"
#include "game/Save/GameData.h"
#include "game/Track/Track.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_atan.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_mtx33.h"
#include "libs/NitroSDK/fx/fx_sincos.h"
#include "libs/NitroSDK/fx/fx_vec.h"

typedef struct Blk_020352d0 Blk_020352d0;
typedef struct Ent_020353c0 Ent_020353c0;
typedef struct G64_02035530 G64_02035530;
typedef struct G_020353c0 G_020353c0;
typedef struct Hdr_02035a50 Hdr_02035a50;
typedef struct Hit_01ffe080_Track_Raycast Hit_01ffe080_Track_Raycast;
typedef struct Key_020352d0 Key_020352d0;
typedef struct Mtx33_02036104 Mtx33_02036104;
typedef struct Ray_01ffe3c0_Track_UpdateRay Ray_01ffe3c0_Track_UpdateRay;
typedef struct Src_02036000 Src_02036000;
typedef struct Sub40_02035a50 Sub40_02035a50;
typedef struct Sub64_02035530 Sub64_02035530;
typedef struct TriTbl_0203504c TriTbl_0203504c;
typedef struct UnkRacer_02028634_Racer_SpinOutFromNormal UnkRacer_02028634_Racer_SpinOutFromNormal;
typedef struct UnkStruct_Mgr1f_ProjectilePool_Fire UnkStruct_Mgr1f_ProjectilePool_Fire;
typedef struct Vec_01ffe080 Vec_01ffe080;
typedef struct Vec_02028634 Vec_02028634;
typedef struct Vec_02035a50 Vec_02035a50;
typedef struct World_01ffe080_Track_Raycast World_01ffe080_Track_Raycast;
typedef struct World_0203504c World_0203504c;

struct Ent_020353c0 {
    u8 pad0[0x18];
    s32 f18;
    s32 f1c;
    u8 pad20[0x28 - 0x20];
};

struct G_020353c0 {
    u8 pad0[0x174];
    SaveData sub;
};

struct TriTbl_0203504c {
    PathNode *tris;
};

struct World_0203504c {
    u8 pad0[0x2658];
    TriTbl_0203504c *f2658;
};

struct Blk_020352d0 { s32 w[9]; };

struct Key_020352d0 { u32 v; };

struct Sub64_02035530 {
    u8 pad0[0xec];
    u8 fec[4];
};

struct G64_02035530 {
    u8 pad0[0x174];
    Sub64_02035530 sub;
    u8 pad264[0xbcc - 0x264];
    u8 fbcc;
};

struct Vec_02035a50 { s32 x, y, z; };

struct Sub40_02035a50 { u8 pad0[0x10]; void *f10; };

struct Hdr_02035a50 { u32 f0; };

struct Mtx33_02036104 { fx32 m[9]; };

struct Src_02036000 {
    u8 pad0[4];
    VecFx32 pos;
};

static inline fx32 FxMul_0203504c(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline void FromS16_0203504c(s32 *out, const s16 *v)
{
    out[0] = v[0];
    out[1] = v[1];
    out[2] = v[2];
}

static inline void Add_0203504c(s32 *out, const VecFx32 *a, const VecFx32 *b)
{
    fx32 z = a->z + b->z;
    fx32 y = a->y + b->y;
    fx32 x = a->x + b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Neg_0203504c(s32 *out, const VecFx32 *a)
{
    fx32 z = -a->z;
    fx32 y = -a->y;
    fx32 x = -a->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Scale_0203504c(s32 *out, const VecFx32 *v, fx32 s)
{
    fx32 z = FxMul_0203504c(v->z, s);
    fx32 y = FxMul_0203504c(v->y, s);
    fx32 x = FxMul_0203504c(v->x, s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Sub_0203504c(s32 *out, const VecFx32 *a, const VecFx32 *b)
{
    fx32 z = a->z - b->z;
    fx32 y = a->y - b->y;
    fx32 x = a->x - b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline VecFx32 *Row_0203504c(Mtx_0203504c *m, int i)
{
    return (VecFx32 *)&m->m[i * 3];
}

#pragma thumb on

extern "C" void Trap_PlaceOnTrack(Obj_0203504c *self)
{
    World_0203504c **wp = (World_0203504c **)&gTrack;
    World_0203504c **wp2;
    VecFx32 n;
    VecFx32 start;
    RayHit hit;
    VecFx32 v;
    VecFx32 c;
    VecFx32 tn;
    VecFx32 ts;
    VecFx32 dir;
    VecFx32 sc;
    VecFx32 nc;
    VecFx32 nv;
    VecFx32 u2;
    VecFx32 u1;
    VecFx32 t2;
    VecFx32 t1;
    PathNode *tris;
    PathNode *a;
    PathNode *b;
    s32 idx;
    s32 idx2;

    idx = Track_FindNearestPathNode((Track *)*wp, (Vec_020339e8 *)&self->pos);
    FromS16_0203504c((s32 *)&tn, (*wp)->f2658->tris[idx].up);
    n = tn;
    Add_0203504c((s32 *)&ts, &self->pos, &n);
    start = ts;
    Neg_0203504c((s32 *)&dir, &n);
    if (Track_Raycast((World_01ffe080_Track_Raycast *)*wp, (const Vec_01ffe080 *)&start, (const Vec_01ffe080 *)&dir, 1, (Hit_01ffe080_Track_Raycast *)&hit, 0x14000)) {
        Entity_SetTrackSection((u8 *)self, hit.section);
        self->pos = hit.pos;
        if (self->f13c == 0x12) {
            Scale_0203504c((s32 *)&sc, &hit.normal, data_021071ac[12]);
            self->pos.x += sc.x;
            self->pos.y += sc.y;
            self->pos.z += sc.z;
        }
    } else {
        n.x = 0;
        n.y = 0x1000;
        n.z = 0;
    }
    wp2 = (World_0203504c **)&gTrack;
    idx = Track_FindNearestPathNode((Track *)*wp2, (Vec_020339e8 *)&self->pos);
    idx2 = Track_GetNextPathNode((Track *)*wp2, idx);
    tris = (*wp2)->f2658->tris;
    a = &tris[idx];
    b = &tris[idx2];
    Sub_0203504c((s32 *)&v, &b->pos, &a->pos);
    VEC_Normalize(&v, &v);
    VEC_CrossProduct(&v, &n, &c);
    VEC_CrossProduct(&c, &n, &v);
    if (self->f138 != 1) {
        Neg_0203504c((s32 *)&nc, &c);
        self->rows[0] = nc;
        self->rows[1] = n;
        Neg_0203504c((s32 *)&nv, &v);
        self->rows[2] = nv;
    } else {
        self->rows[0] = c;
        self->rows[1] = n;
        self->rows[2] = v;
    }
    u1 = *Row_0203504c(&self->m, 1);
    VEC_Normalize(&u1, &u1);
    t1 = u1;
    u2 = *Row_0203504c(&self->m, 2);
    VEC_Normalize(&u2, &u2);
    t2 = u2;
    VEC_CrossProduct(&t1, &t2, Row_0203504c(&self->m, 0));
    VEC_Normalize(Row_0203504c(&self->m, 0), Row_0203504c(&self->m, 0));
    VEC_CrossProduct(Row_0203504c(&self->m, 0), &t1, Row_0203504c(&self->m, 2));
    VEC_Normalize(Row_0203504c(&self->m, 2), Row_0203504c(&self->m, 2));
    self->rows[1] = t1;
}

#pragma thumb reset

/* w13: 64-bit LCG random context (gRandom) and the g-state at gGameData+0xb0c. */

static inline u32 Rand32_w13(Random *c, u32 max) {
    c->x = c->mul * c->x + c->add;
    if (max == 0) {
        return (u32)(c->x >> 32);
    }
    return (u32)(((c->x >> 32) * max) >> 32);
}

#pragma thumb on

void Trap_Reset(Trap *o)
{
    o->base.position.x = o->homePosition.x;
    o->base.position.y = o->homePosition.y;
    o->base.position.z = o->homePosition.z;
    (*(Blk_020352d0 *)&o->base.rotation) = (*(Blk_020352d0 *)&o->homeRotation);
    if (o->kind == 0x10 || o->kind == 0x11) {
        o->height = Rand32_w13(&data_0211514c, 0x5dc000);
    } else {
        o->height = 0;
    }
    if (o->type == 1) {
        Trap_ChooseEnemyDirection((Obj_02035e74 *)o);
    } else if (o->type == 0) {
        o->verticalSpeed = 0;
        o->popupDelay = 200;
        Trap_UpdatePopup((Obj_02036000 *)o);
    } else if (o->type == 2) {
        if (((Key_020352d0 *)data_021071ac)[11].v == o->speed) {
            o->speed = -0x1000;
            o->turnSpeed = -0xcd;
        } else {
            o->speed = 0x1000;
            o->turnSpeed = 0xcd;
        }
        o->timer = 0x6e;
        o->angle = 0;
    }
}

#pragma thumb reset

struct Child_020353c0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14(s32);
    VecFx32 pos;
    Blk_020353c0 blk;
};

struct Obj_020353c0_Trap_Destroy {
    u8 pad0[4];
    VecFx32 pos;
    u8 pad10[0x40 - 0x10];
    TutorialHud *f40;
    u8 pad44[0x13c - 0x44];
    s32 f13c;
    u8 pad140[0x148 - 0x140];
    s32 f148;
    Child_020353c0 *f14c;
    u8 f150;
    u8 f151;
    u8 pad152[2];
    s32 f154;
};

static inline void Play_020353c0(u32 key, Src_020353c0 *src)
{
    if (src == 0) {
        AudioManager_PlayEffect2D(gAudioManager, (void *)key);
    } else {
        VecFx32 v;
        const VecFx32 *pp = &src->pos;
        v.x = pp->x;
        v.y = pp->y;
        v.z = pp->z;
        ((void (*)(void *, u32, VecFx32 *))AudioManager_PlayEffect3D)(gAudioManager, key, &v);
    }
}

static inline Ent_020353c0 *Cur_020353c0(void)
{
    return (Ent_020353c0 *)&gTrackTable->infos.entries[gTrackTable->current];
}

#pragma thumb on

static inline void Upd3_020353c0(SaveData *s)
{
    SaveData_IncrementU8((s32)s, &s->giantEggsDestroyed);
    if (s->giantEggsDestroyed >= 0xd)
        SaveData_UnlockChallenge(s, 0x2e);
}

static inline void Upd4_020353c0(SaveData *s)
{
    SaveData_IncrementU8((s32)s, &s->creaturesDestroyed);
    if (s->creaturesDestroyed >= 10)
        SaveData_UnlockChallenge(s, 0x30);
}

void Trap_Destroy(Obj_020353c0_Trap_Destroy *o, Src_020353c0 *src)
{
    Play_020353c0(kTrapSounds[o->f13c].destroy, src);
    if (o->f13c == 0 && src->f834 == 0 && src->f83c == 0xd && Cur_020353c0()->f18 == 1 && Cur_020353c0()->f1c == 0) {
        Upd3_020353c0(&(*(G_020353c0 * *)&gGameData)->sub);
    } else if ((u32)(o->f13c - 10) <= 1 && src->f834 == 0 && src->f83c == 0x10 && Cur_020353c0()->f18 == 6 && Cur_020353c0()->f1c == 1) {
        Upd4_020353c0(&(*(G_020353c0 * *)&gGameData)->sub);
    }
    if (o->f14c != 0) {
        o->f14c->pos = o->pos;
        o->f14c->blk = src->blk;
        o->f14c->v14(1);
    }
    if (o->f148 != 0) {
        AnimPlayer_Play((Obj_02004b18 *)o->f40->uiPackage, o->f148, 2, 0x1000, 0, 0);
        o->f151 = 1;
    } else {
        o->f40->base.visible = 0;
        o->f154 = 0x168;
        o->f151 = 1;
    }
}

#pragma thumb reset

struct Hnd_02035530 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual BOOL v15(Racer *e, Trap *o);
    virtual void v16(Trap *o, Racer *e);
};

struct G6c_02035530_Trap_Update {
    u8 pad0[0x60];
    Hnd_02035530 *f60;
    u8 pad64[0x774 - 0x64];
    s32 f774;
    u8 pad778[0x77c - 0x778];
    s32 f77c;
};

static inline BOOL Done_02035530(AnimPlayer *t)
{
    return (t->current.anim == t->defaultAnim || (t->current.mode == 2 && t->current.loops == 1)) && t->isBlending == 0 && t->hasQueued == 0;
}

static inline void PlayAt_02035530(u32 key, const VecFx32 *pp)
{
    VecFx32 v;
    v.x = pp->x;
    v.y = pp->y;
    v.z = pp->z;
    ((void (*)(void *, u32, VecFx32 *))AudioManager_PlayEffect3D)(gAudioManager, key, &v);
}

static inline void Play_02035530(u32 key, Racer *src)
{
    if (src == 0) {
        AudioManager_PlayEffect2D(gAudioManager, (void *)key);
    } else {
        PlayAt_02035530(key, &src->base.pos);
    }
}

static inline fx32 AbsDiff_02035530(fx32 a, fx32 b)
{
    b = a - b;
    return b < 0 ? -b : b;
}

static inline void SetTrk_02035530(Sub64_02035530 *s) { SaveData_IncrementU32((s32)s, s->fec); }
static inline Sub64_02035530 *Sub_02035530(void)
{
    return &(*(G64_02035530 * *)&gGameData)->sub;
}

static inline void VSub_02035530(s32 *o, const VecFx32 *a, const VecFx32 *b)
{
    fx32 rz = a->z - b->z;
    fx32 ry = a->y - b->y;
    fx32 rx = a->x - b->x;
    o[0] = rx;
    o[1] = ry;
    o[2] = rz;
}

static inline BOOL IsK_02035530(Racer *e)
{
    return e->state == 2 || e->state == 1;
}

static inline void Norm_02035530(VecFx32 *o, const VecFx32 *v)
{
    VecFx32 d;
    d.x = v->x;
    d.y = v->y;
    d.z = v->z;
    VEC_Normalize(&d, &d);
    *o = d;
}

static inline void Push_02035530(Racer *e, const VecFx32 *pos)
{
    s32 k = 0x8000;
    VecFx32 t;
    VecFx32 a;
    VSub_02035530((s32 *)&t, &e->base.pos, pos);
    Norm_02035530(&a, &t);
    Racer_SpinOutFromNormal((UnkRacer_02028634_Racer_SpinOutFromNormal *)e, (const Vec_02028634 *)&a, &k);
}

#define ABS_(x) ((x) < 0 ? -(x) : (x))
#define MAX_(a, b) ((a) >= (b) ? (a) : (b))

#pragma thumb on

void Trap_Update(Trap *o)
{
    if (o->destroyed) {
        if (o->base.model->unk_4) {
            AnimPlayer *t = o->base.model->animPlayer;
            if ((t->current.anim == t->defaultAnim || (t->current.mode == 2 && t->current.loops == 1)) && t->isBlending == 0 && t->hasQueued == 0) {
                o->base.model->unk_4 = 0;
                o->respawnFrames = 0x168;
            }
        }
        if (o->base.model->unk_4 == 0) {
            if (o->respawnFrames != 0)
                o->respawnFrames--;
            if (o->respawnFrames == 0) {
                o->destroyed = 0;
                Trap_Reset(o);
                if (o->base.model->animPlayer != 0)
                    AnimPlayer_PlayDefault((s32)o->base.model->animPlayer, 0);
                o->base.model->unk_4 = 1;
                o->racerInside = 1;
                if (o->kind == 0x12)
                    AnimPlayer_Play((Obj_02004b18 *)o->base.model->animPlayer, (s32)o->attackAnim, 0, 0x1000, 0, 0);
            }
        }
    } else {
        switch (o->type) {
        case 1:
            Trap_UpdateEnemy((Obj_02035a50_Trap_UpdateEnemy *)o);
            break;
        case 0:
            Trap_UpdatePopup((Obj_02036000 *)o);
            break;
        case 2:
            Trap_UpdateObstacle(o);
            break;
        }
        if ((u32)(o->kind - 0x10) <= 1) {
            o->height += 0x2000;
            if (o->height > data_021071ac[0x15])
                o->height = 0;
            o->base.position = o->homePosition;
            o->base.position.y += o->height;
        }
        if (o->kind == 0x12)
            o->canHit = Done_02035530(o->base.model->animPlayer);
        if (o->canHit != 0) {
            VecFx32 pos;
            BOOL hit;
            s32 i;
            pos.x = o->base.position.x;
            pos.y = o->base.position.y;
            pos.z = o->base.position.z;
            hit = FALSE;
            for (i = 0; i < (*(G6c_02035530_Trap_Update * *)&gRace)->f774; i++) {
                Racer *e = gRacers[i];
                fx32 d, dy, dz, r;
                Racer_UpdateNearestTrap(e, o);
                d = AbsDiff_02035530(pos.x, e->base.pos.x);
                dy = AbsDiff_02035530(pos.y, e->base.pos.y);
                dz = AbsDiff_02035530(pos.z, e->base.pos.z);
                d = MAX_(d, MAX_(dy, dz));
                r = FX_Mul(0xc00, kCharacters[e->character].bodyRadius) + o->radius;
                if (r > d && r > VEC_Distance(&pos, &e->base.pos)) {
                    hit = TRUE;
                    e->defencesHit++;
                    if ((IsK_02035530(e) || e->shieldTimer > 0 || e->allStarTimer > 0) && o->type != 3 && (*(G64_02035530 * *)&gGameData)->fbcc == 0) {
                        (*(G6c_02035530_Trap_Update * *)&gRace)->f60->v16(o, e);
                        if (e->controllerType == 0)
                            SetTrk_02035530(Sub_02035530());
                        Trap_Destroy((Obj_020353c0_Trap_Destroy *)o, (Src_020353c0 *)e);
                        if (e->shieldTimer > 0) {
                            s32 v = e->shieldTimer;
                            if (v > 0x10)
                                v = 0x10;
                            e->shieldTimer = v;
                        }
                    } else if (*(volatile s32 *)&e->state != 3 && o->racerInside == 0 && (*(G6c_02035530_Trap_Update * *)&gRace)->f77c == 2) {
                        Play_02035530(kTrapSounds[o->kind].hit, e);
                        if (o->attackAnim != 0 && o->kind != 0xa && o->kind != 0x12)
                            AnimPlayer_Play((Obj_02004b18 *)o->base.model->animPlayer, (s32)o->attackAnim, 0, 0x1000, 0, 0);
                        if (!(*(G6c_02035530_Trap_Update * *)&gRace)->f60->v15(e, o)) {
                            if (o->type == 0 || o->type == 2) {
                                Push_02035530(e, &pos);
                            } else if (o->type == 3) {
                                e->bumperHits++;
                                Push_02035530(e, &pos);
                            } else if (o->kind == 0x12) {
                                Push_02035530(e, &pos);
                                Trap_Destroy((Obj_020353c0_Trap_Destroy *)o, (Src_020353c0 *)e);
                            } else {
                                Racer_FlipOut((UnkStruct_02028a4c *)e);
                            }
                        }
                    }
                }
            }
            o->racerInside = hit;
        } else {
            o->racerInside = 0;
        }
    }
    Model_UpdateAnims(o->base.model);
}

#pragma thumb reset

struct Fx_02035a50 {
    s32 v;
    Fx_02035a50(s32 a) : v(a) {}
};
extern "C" Fx_02035a50 data_0210724c;
static inline Fx_02035a50 operator-(const Fx_02035a50 &a) { return Fx_02035a50(-a.v); }
static inline Fx_02035a50 operator-(const Fx_02035a50 &a, const Fx_02035a50 &b) { return Fx_02035a50(a.v - b.v); }
static inline Fx_02035a50 &operator+=(Fx_02035a50 &a, const Fx_02035a50 &b) { a.v += b.v; return a; }
static inline bool operator<(const Fx_02035a50 &a, const Fx_02035a50 &b) { return a.v < b.v; }
static inline bool operator<=(const Fx_02035a50 &a, const Fx_02035a50 &b) { return a.v <= b.v; }

struct Racer_02035a50 : Hdr_02035a50 {
    Vec_02035a50 pos;
};

struct Obj_02035a50_Trap_UpdateEnemy {
    u8 pad0[4];
    Vec_02035a50 pos;
    u8 pad10[0x40 - 0x10];
    Sub40_02035a50 *f40;
    u8 pad44[0x50 - 0x44];
    Vec_02035a50 f50;
    u8 pad5c[0x74 - 0x5c];
    u8 b74;
    u8 pad75[3];
    Vec_02035a50 f78;
    u8 pad84[0xfc - 0x84];
    Vec_02035a50 dir;
    s32 f108;
    s32 f10c;
    Fx_02035a50 f110;
    Fx_02035a50 f114;
    Fx_02035a50 f118;
    u8 b11c;
    u8 pad11d[3];
    s32 f120;
    u8 pad124[4];
    s32 f128;
    u8 pad12c[0x13c - 0x12c];
    s32 f13c;
    u8 pad140[4];
    s32 f144;
};


#define ABSZ_(a, z) ((a) < (z) ? -(a) : (a))
#define ABS_02035a50(a) ((a) < 0 ? -(a) : (a))
#define MAX_02035a50(a, b) ((a) >= (b) ? (a) : (b))

static inline fx32 FxMul_02035a50(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline void PlaySnd_02035a50(u32 key, Racer_02035a50 *src)
{
    if (src == 0) {
        AudioManager_PlayEffect2D((*(void * *)&gAudioManager), (void *)key);
    } else {
        Vec_02035a50 v;
        const Vec_02035a50 *pp = &src->pos;
        v.x = pp->x;
        v.y = pp->y;
        v.z = pp->z;
        ((void (*)(void *, u32, Vec_02035a50 *))AudioManager_PlayEffect3D)((*(void * *)&gAudioManager), key, &v);
    }
}

static inline void Scale_02035a50(s32 *o, const Vec_02035a50 *a, fx32 k)
{
    fx32 rz = FxMul_02035a50(a->z, k);
    fx32 ry = FxMul_02035a50(a->y, k);
    fx32 rx = FxMul_02035a50(a->x, k);
    o[0] = rx;
    o[1] = ry;
    o[2] = rz;
}

static inline void VAdd_02035a50(s32 *o, const Vec_02035a50 *a, const Vec_02035a50 *b)
{
    fx32 rz = a->z + b->z;
    fx32 ry = a->y + b->y;
    fx32 rx = a->x + b->x;
    o[0] = rx;
    o[1] = ry;
    o[2] = rz;
}

static inline void VSub_02035a50(s32 *o, const Vec_02035a50 *a, const Vec_02035a50 *b)
{
    fx32 rz = a->z - b->z;
    fx32 ry = a->y - b->y;
    fx32 rx = a->x - b->x;
    o[0] = rx;
    o[1] = ry;
    o[2] = rz;
}

static inline s32 Dist_02035a50(const Vec_02035a50 *a, const Vec_02035a50 *b)
{
    s32 dx = ABS_02035a50(a->x - b->x);
    s32 dy = ABS_02035a50(a->y - b->y);
    s32 dz = ABS_02035a50(a->z - b->z);
    return MAX_02035a50(dx, MAX_02035a50(dy, dz));
}

#pragma thumb on

void Trap_UpdateEnemy(Obj_02035a50_Trap_UpdateEnemy *o)
{
    Vec_02035a50 w;
    Vec_02035a50 d;
    Vec_02035a50 v;
    s32 best;
    s32 i;
    s32 n;
    s32 bestd;
    s32 diff;
    s32 cs, sn;

    if (o->f120 == 0) {
        return;
    }
    if (o->f120 == 2) {
        Scale_02035a50((s32 *)&v, &o->dir, o->f108);
        VAdd_02035a50((s32 *)&w, &o->pos, &v);
        w.y += 0x14000;
        o->f50.x = w.x;
        o->f50.y = w.y;
        o->f50.z = w.z;
        Track_UpdateRay((World_01ffe3c0 *)(*(void * *)&gTrack), (Ray_01ffe3c0_Track_UpdateRay *)&o->f50, o->b11c);
        o->b11c = 0;
        if (o->b74 && ABS_02035a50(o->pos.y - o->f78.y) < 0xa000) {
            o->pos.x = o->f78.x;
            o->pos.y = o->f78.y;
            o->pos.z = o->f78.z;
        } else {
            Trap_ChooseEnemyDirection((Obj_02035e74 *)o);
            o->b11c = 1;
        }
        if (--o->f10c == 0) {
            Trap_ChooseEnemyDirection((Obj_02035e74 *)o);
            PlaySnd_02035a50(data_020ec524[o->f13c].id, 0);
        }
    } else if (o->f120 == 1) {
        o->f110 += o->f118;
        if (ABSZ_(o->f114 - o->f110, (*(Fx_02035a50 *)data_021071ac)) <= ABSZ_(o->f118, data_0210724c)) {
            o->f120 = 2;
            o->f110 = o->f114;
            AnimPlayer_Play((Obj_02004b18 *)o->f40->f10, o->f144, 0, 0x1000, 4, 0);
            AnimPlayer_SetDefault((AnimPlayer *)o->f40->f10, o->f144, 0x1000, 0);
            PlaySnd_02035a50(data_020ec520[o->f13c].id, 0);
        }
        cs = (s32)(FX_CosFx64c(o->f110.v) >> 20);
        sn = (s32)(FX_SinFx64c(o->f110.v) >> 20);
        MTX_RotY33_((fx32 *)&o->pad0[0x10], sn, cs);
    } else if (o->f120 == 3) {
        best = -1;
        bestd = 0x7fffffff;
        for (i = 0, n = *(s32 *)((*(u8 * *)&gRace) + 0x774); i < n; i++) {
            s32 m = Dist_02035a50(&o->pos, &((Racer_02035a50 * *)gRacers)[i]->pos);
            if (m < bestd) {
                best = i;
                bestd = m;
            }
        }
        VSub_02035a50((s32 *)&d, &((Racer_02035a50 * *)gRacers)[best]->pos, &o->pos);
        VEC_Normalize((const VecFx32 *)&d, (VecFx32 *)&d);
        diff = FX_Atan2(d.x, d.z) - o->f110.v;
        if (diff > 0x3244) {
            diff -= 0x6488;
        } else if (diff < -0x3244) {
            diff += 0x6488;
        }
        if (diff > 0) {
            o->f110.v += 0x29;
        } else if (diff < 0) {
            o->f110.v -= 0x29;
        }
        cs = (s32)(FX_CosFx64c(o->f110.v) >> 20);
        sn = (s32)(FX_SinFx64c(o->f110.v) >> 20);
        MTX_RotY33_((fx32 *)&o->pad0[0x10], sn, cs);
        if (o->f128 == 0) {
            if (ABS_02035a50(diff) < 0xcd && bestd < 0x1f4000) {
                PlaySnd_02035a50(data_020ec51c[o->f13c].id, ((Racer_02035a50 * *)gRacers)[best]);
                ProjectilePool_Fire((UnkStruct_Mgr1f_ProjectilePool_Fire *)(*(void * *)&data_027e0068), (UnkStruct_0201f328_a *)o, 5, 0, (u32)((Racer_02035a50 * *)gRacers)[best], 0, 0);
                o->f128 = 300;
                if (o->f144 != 0) {
                    AnimPlayer_Play((Obj_02004b18 *)o->f40->f10, o->f144, 0, 0x1000, 0, 0);
                }
            }
        } else {
            o->f128--;
        }
    }
}

#pragma thumb reset

/* w13: 64-bit LCG random context (gRandom) and the g-state at gGameData+0xb0c. */

#define ABS_02035e74(a) ((a) < 0 ? -(a) : (a))
#define MAX_02035e74(a, b) ((a) >= (b) ? (a) : (b))

static inline void SetV_02035e74(s32 *v, s32 x, s32 y, s32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

#pragma thumb on

void Trap_ChooseEnemyDirection(Obj_02035e74 *o)
{
    s32 dx;
    s32 dy;
    s32 dz;
    s32 r;

    if (o->f120 != 2 && o->f120 != 1) {
        return;
    }
    dx = ABS_02035e74(o->pos.x - o->tgt.x);
    dy = ABS_02035e74(o->pos.y - o->tgt.y);
    dz = ABS_02035e74(o->pos.z - o->tgt.z);
    dx = MAX_02035e74(dx, MAX_02035e74(dy, dz));
    if (dx > 0x64000) {
        Vec_02035e74 v;
        SetV_02035e74((s32 *)&v, o->tgt.x - o->pos.x, o->tgt.y - o->pos.y, o->tgt.z - o->pos.z);
        o->dir.x = v.x;
        o->dir.y = v.y;
        o->dir.z = v.z;
        o->dir.y = 0;
        o->f10c = 200;
    } else {
        do {
            s32 a = Rand32_w13(&data_0211514c, 0x2000);
            s32 b = Rand32_w13(&data_0211514c, 0x2000);
            o->dir.x = a - 0x1000;
            o->dir.y = 0;
            o->dir.z = b - 0x1000;
        } while (o->dir.x == 0 && o->dir.z == 0);
        o->f10c = 100;
    }
    VEC_Normalize((const VecFx32 *)&o->dir, (VecFx32 *)&o->dir);
    o->f120 = 1;
    AnimPlayer_Play((Obj_02004b18 *)o->f40->f10, o->f140, 0, 0x1000, 4, 0);
    AnimPlayer_SetDefault((AnimPlayer *)o->f40->f10, o->f140, 0x1000, 0);
    r = FX_Atan2(o->dir.x, o->dir.z);
    o->f114 = r;
    if (r < o->f110) {
        o->f118 = -0x3d;
    } else {
        o->f118 = 0x3d;
    }
}

#pragma thumb reset

static inline void Play_02036000(u32 key, Src_02036000 *src)
{
    if (src == 0) {
        AudioManager_PlayEffect2D(gAudioManager, (void *)key);
    } else {
        VecFx32 v;
        const VecFx32 *pp = &src->pos;
        v.x = pp->x;
        v.y = pp->y;
        v.z = pp->z;
        ((void (*)(void *, u32, VecFx32 *))AudioManager_PlayEffect3D)(gAudioManager, key, &v);
    }
}

#pragma thumb on

void Trap_UpdatePopup(Obj_02036000 *o)
{
    if (o->f12c != 0) {
        o->f12c--;
    }
    if (o->f12c == 0 && o->f130 <= data_021071ac[5]) {
        o->f134 = 0xf000;
        o->f130 = 0;
        o->f12c = 200;
        AnimPlayer_Play((Obj_02004b18 *)o->f40->f10, o->f144, 0, 0x1000, 0, 0);
        Play_02036000(data_020ec528[o->f13c].k0, 0);
    }
    if (o->f130 >= data_021071ac[10]) {
        o->f130 = *(volatile fx32 *)&o->f130 + o->f134;
        o->f134 -= 0x4cd;
        if (o->f130 <= data_021071ac[9]) {
            Play_02036000(data_020ec52c[o->f13c].k, 0);
        }
    }
    o->f150 = 0;
}

#pragma thumb reset

static inline fx32 Mul_02036104(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800) >> 12);
}

static inline void SetV_02036104(s32 *v, fx32 x, fx32 y, fx32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void Scale_02036104(s32 *out, const s32 *in, fx32 s)
{
    SetV_02036104(out, Mul_02036104(in[0], s), Mul_02036104(in[1], s), Mul_02036104(in[2], s));
}

static inline VecFx32 *Row_02036104(Mtx33_02036104 *m, int i)
{
    return (VecFx32 *)&m->m[i * 3];
}

#pragma thumb on

void Trap_UpdateObstacle(Trap *o)
{
    Mtx33_02036104 mtx;
    VecFx32 b;
    VecFx32 a;
    fx32 s;
    fx32 r;
    s32 one;
    s32 t;
    u16 idx;
    fx32 f;

    if (--o->timer == 0) {
        o->timer = 220;
        o->speed = -o->speed;
        o->turnSpeed = -o->turnSpeed;
    }
    t = o->timer;
    if (t > 110) {
        t = 220 - t;
    }
    s = (t << 12) / 30;
    s = *((s <= 0x1000) ? &s : (one = 0x1000, &one));
    r = s;
    f = o->speed;
    Scale_02036104((s32 *)&a, (s32 *)&o->direction, f);
    Scale_02036104((s32 *)&b, (s32 *)&a, r);
    o->base.position.x += b.x;
    o->base.position.y += b.y;
    o->base.position.z += b.z;
    o->angle += FX_Mul(o->turnSpeed, s);
    if (o->angle > data_021071ac[15]) {
        o->angle -= 0x6488;
    } else if (o->angle < data_021071ac[2]) {
        o->angle += 0x6488;
    }
    idx = (u16)(((s64)o->angle * 0x28be60db9391ULL + 0x80000000000ULL) >> 44);
    MTX_RotAxis33((Mtx33_020cc738 *)&mtx, Row_02036104(&(*(Mtx33_02036104 *)&o->homeRotation), 2), FX_SinCosTable_[(idx >> 4) * 2], FX_SinCosTable_[(idx >> 4) * 2 + 1]);
    Mtx33_Mul((const Mtx33_01ffeb98 *)&(*(Mtx33_02036104 *)&o->homeRotation), (const Mtx33_01ffeb98 *)&mtx, (Mtx33_01ffeb98 *)&(*(Mtx33_02036104 *)&o->base.rotation));
}

struct UnkHash_020362ec {
    u32 v;
    UnkHash_020362ec() {}
    UnkHash_020362ec(const UnkHash_020362ec &o) : v(o.v) {}
    bool operator==(const UnkHash_020362ec &o) const { return v == o.v; }
};

struct UnkItem_020362ec {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void GetTypeHash();
    UnkHash_020362ec v4() { UnkHash_020362ec r; ((void (*)(UnkHash_020362ec *, void *))(*(void ***)this)[4])(&r, this); return r; }
};

struct UnkArg_020362ec_Trap_OnProjectileHit {
    u8 pad0[0x50];
    UnkItem_020362ec *f50;
};

struct UnkMgrObj_020362ec {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(Trap *, UnkArg_020362ec_Trap_OnProjectileHit *);
};

struct UnkMgr_020362ec_Trap_OnProjectileHit {
    u8 pad0[0x60];
    UnkMgrObj_020362ec *f60;
};

extern "C" {

BOOL Trap_OnProjectileHit(Trap *o, UnkArg_020362ec_Trap_OnProjectileHit *a)
{
    if (o->base.isActive != 0 && (u32)o->type <= 1) {
    (*(UnkMgr_020362ec_Trap_OnProjectileHit * *)&gRace)->f60->v17(o, a);
    if (!(sRacerTypeHashGuard & 1)) {
        (*(UnkHash_020362ec *)sRacerTypeHash).v = NameHash_FromString(&(*(UnkHash_020362ec *)sRacerTypeHash), (const s8 *)data_02106008);
        sRacerTypeHashGuard |= 1;
    }
    {
        UnkHash_020362ec hs = (*(UnkHash_020362ec *)sRacerTypeHash);
        Trap_Destroy((Obj_020353c0_Trap_Destroy *)o, (Src_020353c0 *)(a->f50->v4() == hs ? a->f50 : 0));
    }
    return TRUE;
    }
    return FALSE;
}

}

void Trap_GetTypeHash(u8 *p0) {
    if ((*(u32 *)sTrapTypeHashGuard & 1) == 0) {
        s32 t0 = NameHash_FromString(sTrapTypeHash, (const s8 *)data_02104aa8);
        *(u32 *)sTrapTypeHash = t0;
        *(u32 *)sTrapTypeHashGuard = (*(u32 *)sTrapTypeHashGuard | 1);
    }
    *(u32 *)p0 = *(u32 *)sTrapTypeHash;
}

#pragma thumb reset

