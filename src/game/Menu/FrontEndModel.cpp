// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Menu/FrontEndModel.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/Display.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Graphics/Trail.h"
#include "engine/Model/AnimPlayer.h"
#include "engine/Model/Model.h"
#include "engine/Model/ModelAnim.h"
#include "engine/Model/ModelData.h"
#include "engine/Resource/AssetCache.h"
#include "engine/Resource/ResourceManager.h"
#include "game/Items/Projectile.h"
#include "game/Racer/Racer.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_mtx33.h"
#include "libs/NitroSDK/fx/fx_sincos.h"
#include "libs/NitroSystem/g3d/glbstate.h"
#include "libs/NitroSystem/g3d/util.h"

typedef struct UnkMgr_0204966c UnkMgr_0204966c;
typedef struct UnkStruct_020051b0_AssetCache_Release UnkStruct_020051b0_AssetCache_Release;
typedef struct UnkStruct_020051b0_Obj UnkStruct_020051b0_Obj;
typedef struct UnkVec_0204966c UnkVec_0204966c;

struct UnkVec_0204966c {
    s32 size;
    s32 cap;
    void **data;
};

struct UnkMgr_0204966c {
    UnkVec_0204966c a;
    UnkVec_0204966c b;
    s32 f18;
};

extern "C" void _ZdaPv(void *p);
extern "C" void *_Znam(u32 size);

#pragma thumb on

void FrontEndTween_Update(FrontEndTween *o) {
    if (o->step.x != 0 || o->step.y != 0 || o->step.z != 0) {
        if ((o->step.x > 0 && o->target.x - o->current.x > o->step.x) || (o->step.x < 0 && o->target.x - o->current.x < o->step.x)) {
            o->current.x += o->step.x;
        } else {
            o->current.x = o->target.x;
            o->step.x = 0;
        }
        if ((o->step.y > 0 && o->target.y - o->current.y > o->step.y) || (o->step.y < 0 && o->target.y - o->current.y < o->step.y)) {
            o->current.y += o->step.y;
        } else {
            o->current.y = o->target.y;
            o->step.y = 0;
        }
        if ((o->step.z > 0 && o->target.z - o->current.z > o->step.z) || (o->step.z < 0 && o->target.z - o->current.z < o->step.z)) {
            o->current.x += o->step.z;
        } else {
            o->current.z = o->target.z;
            o->step.z = 0;
        }
    }
}

#pragma thumb reset

/* 0xcc-byte element (array of 2 inside the 0x200 object built by FrontEndScene_ctor). */

static inline void w56_vcpy(VecFx32 *o, const VecFx32 *a) {
    o->x = a->x;
    o->y = a->y;
    o->z = a->z;
}

static inline void w56_vset(VecFx32 *o, fx32 x, fx32 y, fx32 z) {
    o->x = x;
    o->y = y;
    o->z = z;
}

static inline void w56_vsub(const VecFx32 *a, const VecFx32 *b, VecFx32 *o) {
    fx32 z = a->z - b->z;
    fx32 y = a->y - b->y;
    fx32 x = a->x - b->x;
    o->x = x;
    o->y = y;
    o->z = z;
}

static inline void w56_set_init(FrontEndTween *s) {
    w56_vcpy(&s->step, &gVecZero);
    w56_vcpy(&s->current, &gVecZero);
    w56_vcpy(&s->target, &gVecZero);
}

/* d/z: caller-owned fx32[3] temporaries (kept on the stack like the original inline temps) */
static inline void w56_set_reset(FrontEndTween *s, fx32 *d, fx32 *z) {
    w56_vset((VecFx32 *)z, 0, 0, 0);
    w56_vsub(&s->target, &s->current, (VecFx32 *)d);
    w56_vcpy(&s->delta, (VecFx32 *)d);
    w56_vcpy(&s->target, (VecFx32 *)z);
    w56_vcpy(&s->current, (VecFx32 *)z);
    w56_vcpy(&s->step, (VecFx32 *)z);
}

#pragma thumb on
FrontEndModel *FrontEndModel_ctor(FrontEndModel *o) {
    fx32 z[3];
    fx32 one[3];
    fx32 z1[3];
    fx32 z2[3];
    fx32 d1[3];
    fx32 d2[3];
    w56_set_init(&o->position);
    w56_set_init(&o->rotation);
    o->key.hash = -1;
    o->unk_a0 = 5;
    o->modelName.hash = -1;
    o->model = 0;
    o->animCount = 0;
    o->animCapacity = 4;
    o->anims = (ModelAnim **)_Znam(o->animCapacity * 4);
    o->packageKey.hash = -1;
    o->pendingTextureCount = 0;
    o->unk_c0 = 0;
    o->textureResource = 0;
    o->textureKey.hash = -1;
    w56_vset((VecFx32 *)z, 0, 0, 0);
    w56_vcpy(&o->drawPosition, (VecFx32 *)z);
    w56_vset((VecFx32 *)one, 0x1000, 0x1000, 0x1000);
    w56_vcpy(&o->scale, (VecFx32 *)one);
    MTX_Identity33_(o->drawRotation.a);
    w56_set_reset(&o->position, d1, z1);
    w56_set_reset(&o->rotation, d2, z2);
    return o;
}

s32 FrontEndModel_dtor(s32 p0) {
    _ZdaPv((void *)*(u32 *)((u8 *)p0 + 0xb4));
    *(u32 *)((u8 *)p0 + 0xb4) = 0;
    return (s32)p0;
}

void FrontEndModel_ResetRenderState(s32 p0) {
    NNS_G3dGlbInit();
    s32 t0 = FX_Mul(0x14000, 0x47);
    s32 t1 = *(u32 *)((u8 *)&gDisplay);
    *(u32 *)((u8 *)t1 + 0x8) = t0;
    ((s32 (*)(...))Display_UpdateProjection)(t1, t1);
    *(u32 *)((u8 *)p0 + 0xbc) = 0;
}

struct UnkObj_0204966c {
    virtual void v0(); virtual void v1();
};

struct UnkStruct_0204966c_FrontEndModel_Unload {
    u8 pad0[0x9c];
    s32 f9c;
    s32 fa0;
    s32 fa4;
    UnkObj_0204966c *fa8;
    s32 fac;
    s32 fb0;
    void **fb4;
    NameHash fb8;
    s32 fbc;
    s32 fc0;
    u32 *fc4;
    s32 fc8;
};

extern "C" {

void FrontEndModel_Unload(UnkStruct_0204966c_FrontEndModel_Unload *o)
{
    s32 j;
    s32 idx;
    UnkMgr_0204966c *m;
    s32 i;
    for (i = 0; i < o->fac; i++) {
        if (o->fb4[i] != 0) {
            AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)gAssetCache, (UnkStruct_020051b0_Obj *)o->fb4[i]);
        }
    }
    o->fac = 0;
    if (o->fa8 != 0) {
        if (o->fa8 != 0) {
            if (o->fa8 != 0) {
                o->fa8->v1();
            }
            o->fa8 = 0;
        }
    }
    if (o->fbc > 0) {
        m = (UnkMgr_0204966c *)gTextureSetupQueue;
        for (idx = m->a.size - 1; idx >= 0; idx--) {
            if (m->b.data[idx] == o) {
                m->a.size--;
                for (j = idx; j < m->a.size; j++) {
                    m->a.data[j] = m->a.data[j + 1];
                }
                m->b.size--;
                for (j = idx; j < m->b.size; j++) {
                    m->b.data[j] = m->b.data[j + 1];
                }
                m->f18--;
            }
        }
    }
    if (o->fc4 != 0) {
        NNS_G3dResDefaultRelease(o->fc4);
        o->fc4 = 0;
        ((void (*)(void *, NameHash, NameHash))ResourceManager_ReleaseResource)(gResourceManager, o->fb8, *(NameHash *)&o->fc8);
        o->fc8 = -1;
    }
    o->f9c = -1;
    o->fa4 = -1;
    if (ResourceManager_IsPackageLoaded(gResourceManager, o->fb8)) {
        ResourceManager_UnloadPackage(gResourceManager, o->fb8);
    }
    o->fb8.hash = -1;
}

}

#pragma thumb reset

/* 0xcc-byte element (array of 2 inside the 0x200 object built by FrontEndScene_ctor). */

/* d/z: caller-owned fx32[3] temporaries (kept on the stack like the original inline temps) */

static inline NameHash NoneH_0204979c(void) {
    NameHash h;
    h.hash = -1;
    return h;
}

#pragma thumb on
void FrontEndModel_Load(W56Elem *o, NameHash h, const char *name, NameHash x) {
    void *res;
    fx32 z[3];
    fx32 one[3];
    fx32 z1[3];
    fx32 z2[3];
    fx32 d1[3];
    fx32 d2[3];
    o->fb8.hash = h.hash;
    o->fa0 = 5;
    res = ((void * (*)(NameHash, const char *, u32, NameHash, u8, u8))ModelData_Load)(o->fb8, name, 0, NoneH_0204979c(), 0, 0);
    o->fa4 = NameHash_FromString(&o->fa4, (const s8 *)name);
    o->fa8 = (u8 *)Model_Create(res);
    o->fa8[0xe] = 2;
    if (res != 0) {
        AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)gAssetCache, (UnkStruct_020051b0_Obj *)res);
    }
    o->f9c = x.hash;
    w56_vset((VecFx32 *)z, 0, 0, 0);
    w56_vcpy(&o->f60, (VecFx32 *)z);
    w56_vset((VecFx32 *)one, 0x1000, 0x1000, 0x1000);
    w56_vcpy(&o->scale, (VecFx32 *)one);
    MTX_Identity33_(o->m);
    w56_set_reset(&o->s0, d1, z1);
    w56_set_reset(&o->s1, d2, z2);
}
#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

void FrontEndModel_LoadAnim(FrontEndModel *o, const char *name) {
    NameHash h;
    NameHash none;
    ModelAnim *e;
    if (o->model != NULL) {
        if (o->model->animPlayer == NULL) {
            Model_CreateAnimPlayer((u8 *)o->model);
        }
        if (o->animCount < o->animCapacity) {
            none.hash = -1;
            h.hash = NameHash_FromString(&h, (const s8 *)name);
            e = (ModelAnim *)ModelAnim_Load(o->packageKey, h, none, 1);
            {
                s32 n = ++o->animCount;
                s32 idx = n - 1;
                o->anims[idx] = e;
            }
        }
    }
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

void FrontEndModel_UnloadAnim(FrontEndModel *o, const char *name) {
    NameHash h;
    u32 key;
    s32 i;
    if (o->model != NULL) {
        h.hash = NameHash_FromString(&h, (const s8 *)name);
        key = o->packageKey.hash + h.hash;
        for (i = 0; i < o->animCount; i++) {
            ModelAnim *e = o->anims[i];
            if (e->key.hash == key) {
                if (e != NULL) {
                    AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)gAssetCache, (UnkStruct_020051b0_Obj *)e);
                }
                if (--o->animCount != 0) {
                    o->anims[i] = o->anims[o->animCount];
                }
            }
        }
    }
}

void FrontEndModel_PlayAnim(FrontEndModel *o, const char *name, u8 flag) {
    NameHash h;
    ModelAnim *found;
    s32 i;
    u32 key;
    if (o->model != NULL && o->model->animPlayer != NULL) {
        h.hash = NameHash_FromString(&h, (const s8 *)name);
        key = o->packageKey.hash + h.hash;
        found = (ModelAnim *)NULL;
        for (i = 0; i < o->animCount; i++) {
            ModelAnim *e = o->anims[i];
            if (e->key.hash == key) {
                found = e;
            }
        }
        if (found != NULL) {
            AnimPlayer_Play((Obj_02004b18 *)o->model->animPlayer, (s32)found, flag != 0, 0x1000, 8, 0);
        }
    }
}

void FrontEndModel_SetDefaultAnim(FrontEndModel *o, const char *name) {
    NameHash h;
    ModelAnim *found;
    s32 i;
    u32 key;
    if (o->model != NULL && o->model->animPlayer != NULL) {
        h.hash = NameHash_FromString(&h, (const s8 *)name);
        key = o->packageKey.hash + h.hash;
        found = (ModelAnim *)NULL;
        for (i = 0; i < o->animCount; i++) {
            ModelAnim *e = o->anims[i];
            if (e->key.hash == key) {
                found = e;
            }
        }
        if (found != NULL) {
            AnimPlayer_SetDefault(o->model->animPlayer, (u32)found, 0x1000, 0);
        }
    }
}

void FrontEndModel_PlayDefaultAnim(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0xa8);
    if (t0 != 0) {
        s32 t1 = *(u32 *)((u8 *)t0 + 0x10);
        if (t1 != 0) {
            AnimPlayer_PlayDefault(t1, 8);
        }
    }
}

void FrontEndModel_MoveTo(FrontEndModel *o, VecFx32 *p, u32 n) {
    fx32 d2[3];
    fx32 d[3];
    fx32 k;
    w56_vsub(p, &o->position.current, (VecFx32 *)d);
    w56_vcpy(&o->position.delta, (VecFx32 *)d);
    if (n != 0) {
        w56_vcpy(&o->position.target, p);
        w56_vcpy(&o->position.step, (VecFx32 *)d);
        k = (n > 0) ? (fx32)((float)(n << 12) + 0.5f) : (fx32)((float)(n << 12) - 0.5f);
        o->position.step.x = ((fx32 (*)(fx32, fx32))FX_Div)(o->position.step.x, k);
        o->position.step.y = ((fx32 (*)(fx32, fx32))FX_Div)(o->position.step.y, k);
        o->position.step.z = ((fx32 (*)(fx32, fx32))FX_Div)(o->position.step.z, k);
    } else {
        w56_vsub(&o->position.target, &o->position.current, (VecFx32 *)d2);
        w56_vcpy(&o->position.delta, (VecFx32 *)d2);
        w56_vcpy(&o->position.target, p);
        w56_vcpy(&o->position.current, &o->position.target);
        o->position.step.x = 0;
        o->position.step.y = 0;
        o->position.step.z = 0;
    }
}
#pragma thumb reset

static inline fx32 w56_wrap(fx32 a) {
    fx32 r = a % 0x6488;
    if (r > 0x6488 / 2) {
        r = -(0x6488 - r);
    }
    return r;
}

#pragma thumb on
void FrontEndModel_RotateTo(FrontEndModel *o, fx32 x, fx32 y, fx32 z, u32 n) {
    fx32 v[3];
    fx32 d[3];
    fx32 e[3];
    fx32 k;
    w56_vset((VecFx32 *)v, x, y, z);
    if (n != 0) {
        o->rotation.target.x = v[0];
        o->rotation.target.y = v[1];
        o->rotation.target.z = v[2];
        w56_vsub((VecFx32 *)v, &o->rotation.current, (VecFx32 *)d);
        d[0] = w56_wrap(d[0]);
        d[1] = w56_wrap(d[1]);
        d[2] = w56_wrap(d[2]);
        {
            fx32 z = o->rotation.current.z + d[2];
            fx32 y = o->rotation.current.y + d[1];
            fx32 x = o->rotation.current.x + d[0];
            e[0] = x;
            e[1] = y;
            e[2] = z;
        }
        w56_vcpy(&o->rotation.target, (VecFx32 *)e);
        o->rotation.current.x = w56_wrap(o->rotation.current.x);
        o->rotation.current.y = w56_wrap(o->rotation.current.y);
        o->rotation.current.z = w56_wrap(o->rotation.current.z);
        w56_vcpy(&o->rotation.step, (VecFx32 *)d);
        k = (n > 0) ? (fx32)((float)(n << 12) + 0.5f) : (fx32)((float)(n << 12) - 0.5f);
        o->rotation.step.x = ((fx32 (*)(fx32, fx32))FX_Div)(o->rotation.step.x, k);
        o->rotation.step.y = ((fx32 (*)(fx32, fx32))FX_Div)(o->rotation.step.y, k);
        o->rotation.step.z = ((fx32 (*)(fx32, fx32))FX_Div)(o->rotation.step.z, k);
    } else {
        o->rotation.target.x = v[0];
        o->rotation.target.y = v[1];
        o->rotation.target.z = v[2];
        o->rotation.current.x = v[0];
        o->rotation.current.y = v[1];
        o->rotation.current.z = v[2];
        o->rotation.step.x = 0;
        o->rotation.step.y = 0;
        o->rotation.step.z = 0;
    }
}
#pragma thumb reset

static inline void w56_vadd(const VecFx32 *a, const VecFx32 *b, VecFx32 *o) {
    fx32 z = a->z + b->z;
    fx32 y = a->y + b->y;
    fx32 x = a->x + b->x;
    o->x = x;
    o->y = y;
    o->z = z;
}

#pragma thumb on
void FrontEndModel_MoveBy(FrontEndModel *o, VecFx32 *delta, u32 n) {
    fx32 np[3];
    fx32 d2[3];
    fx32 d[3];
    fx32 k;
    VecFx32 *pp = &o->position.current;
    VecFx32 *p = (VecFx32 *)np;
    w56_vadd(pp, delta, (VecFx32 *)np);
    w56_vsub(p, &o->position.current, (VecFx32 *)d);
    w56_vcpy(&o->position.delta, (VecFx32 *)d);
    if (n != 0) {
        w56_vcpy(&o->position.target, p);
        w56_vcpy(&o->position.step, (VecFx32 *)d);
        k = (n > 0) ? (fx32)((float)(n << 12) + 0.5f) : (fx32)((float)(n << 12) - 0.5f);
        o->position.step.x = ((fx32 (*)(fx32, fx32))FX_Div)(o->position.step.x, k);
        o->position.step.y = ((fx32 (*)(fx32, fx32))FX_Div)(o->position.step.y, k);
        o->position.step.z = ((fx32 (*)(fx32, fx32))FX_Div)(o->position.step.z, k);
    } else {
        w56_vsub(&o->position.target, &o->position.current, (VecFx32 *)d2);
        w56_vcpy(&o->position.delta, (VecFx32 *)d2);
        w56_vcpy(&o->position.target, p);
        w56_vcpy(&o->position.current, &o->position.target);
        o->position.step.x = 0;
        o->position.step.y = 0;
        o->position.step.z = 0;
    }
}

void FrontEndModel_RotateYBy(FrontEndModel *o, fx32 y, u32 n) {
    fx32 np[3];
    fx32 dv[3];
    fx32 d2[3];
    fx32 d[3];
    fx32 k;
    VecFx32 *pp;
    VecFx32 *p = (VecFx32 *)np;
    w56_vset((VecFx32 *)dv, 0, y, 0);
    pp = &o->rotation.current;
    w56_vadd(pp, (VecFx32 *)dv, (VecFx32 *)np);
    w56_vsub(p, &o->rotation.current, (VecFx32 *)d);
    w56_vcpy(&o->rotation.delta, (VecFx32 *)d);
    if (n != 0) {
        w56_vcpy(&o->rotation.target, p);
        w56_vcpy(&o->rotation.step, (VecFx32 *)d);
        k = (n > 0) ? (fx32)((float)(n << 12) + 0.5f) : (fx32)((float)(n << 12) - 0.5f);
        o->rotation.step.x = ((fx32 (*)(fx32, fx32))FX_Div)(o->rotation.step.x, k);
        o->rotation.step.y = ((fx32 (*)(fx32, fx32))FX_Div)(o->rotation.step.y, k);
        o->rotation.step.z = ((fx32 (*)(fx32, fx32))FX_Div)(o->rotation.step.z, k);
    } else {
        w56_vsub(&o->rotation.target, &o->rotation.current, (VecFx32 *)d2);
        w56_vcpy(&o->rotation.delta, (VecFx32 *)d2);
        w56_vcpy(&o->rotation.target, p);
        w56_vcpy(&o->rotation.current, &o->rotation.target);
        o->rotation.step.x = 0;
        o->rotation.step.y = 0;
        o->rotation.step.z = 0;
    }
}
#pragma thumb reset

#define W56_COS(a) ((fx32)(FX_CosFx64c(a) >> 20))
#define W56_SIN(a) ((fx32)(FX_SinFx64c(a) >> 20))

#pragma thumb on
void FrontEndModel_MakeRotation(void *self, fx32 *m, W56Vec *a) {
    fx32 sx, sy, sz, cx, cy, cz, t, u;
    if (((a->x | a->y) | a->z) == 0) {
        MTX_Identity33_(m);
        return;
    }
    if ((a->x | a->y) == 0) {
        cz = W56_COS(a->z);
        sz = W56_SIN(a->z);
        MTX_RotZ33_(m, sz, cz);
        return;
    }
    if ((a->x | a->z) == 0) {
        cy = W56_COS(a->y);
        sy = W56_SIN(a->y);
        MTX_RotY33_(m, sy, cy);
        return;
    }
    if ((a->y | a->z) == 0) {
        cx = W56_COS(a->x);
        sx = W56_SIN(a->x);
        MTX_RotX33_((u8 *)m, sx, cx);
        return;
    }
    sx = W56_SIN(a->x);
    sy = W56_SIN(a->y);
    sz = W56_SIN(a->z);
    cx = W56_COS(a->x);
    cy = W56_COS(a->y);
    cz = W56_COS(a->z);
    m[0] = (cy * cz) >> 12;
    m[1] = (cy * sz) >> 12;
    m[2] = -sy;
    t = (sx * sy) >> 12;
    m[3] = (t * cz - cx * sz) >> 12;
    m[4] = (t * sz + cx * cz) >> 12;
    m[5] = (sx * cy) >> 12;
    u = (cx * sy) >> 12;
    m[6] = (u * cz + sx * sz) >> 12;
    m[7] = (u * sz - sx * cz) >> 12;
    m[8] = (cx * cy) >> 12;
}

void FrontEndModel_Update(FrontEndModel *o) {
    ((void (*)(void *))FrontEndTween_Update)(o);
    {
        VecFx32 *src = &o->position.current;
        o->drawPosition.x = src->x;
        o->drawPosition.y = src->y;
        o->drawPosition.z = src->z;
    }
    ((void (*)(void *))FrontEndTween_Update)((u8 *)o + 0x30);
    {
        VecFx32 *a = &o->rotation.current;
        if (a->x == gVecZero.x && a->y == gVecZero.y && a->z == gVecZero.z) {
            MTX_Identity33_(((u8 *)&o->drawRotation));
        } else {
            VecFx32 v = o->rotation.current;
            FrontEndModel_MakeRotation(o, (fx32 *)((u8 *)&o->drawRotation), (W56Vec *)&v);
        }
    }
}

void FrontEndModel_unk_0204a00c(s32 p0) {
    if (*(u32 *)((u8 *)p0 + 0xa0) != 0) {
        *(u32 *)((u8 *)p0 + 0xa0) = (*(u32 *)((u8 *)p0 + 0xa0) - 0x1);
    }
}

#pragma thumb reset

