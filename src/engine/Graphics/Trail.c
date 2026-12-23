#include <nitro/types.h>
#include "engine/Graphics/Trail.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Resource/AssetCache.h"
#include "engine/Texture/Texture.h"
#include "game/Entities/Entity.h"
#include "game/HUD/Hud.h"
#include "game/Items/Projectile.h"
#include "game/Loading/LoadingScreen.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_mtx33.h"

typedef struct UnkStruct_020051b0_AssetCache_Release UnkStruct_020051b0_AssetCache_Release;
typedef struct UnkStruct_020051b0_Obj UnkStruct_020051b0_Obj;

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

static inline void SetU(u32 *out, u32 v)
{
    *out = v;
}

static inline void SetV(s32 *v, s32 x, s32 y, s32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void CopyV(VecFx32 *d, const VecFx32 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

Trail *Trail_ctor(Trail *p, Projectile *src, s32 a2, u16 a3, const VecFx32 *pos)
{
    VecFx32 v;
    s32 py;
    s32 pz;
    s32 i;
    fx32 x;
    fx32 y;
    fx32 z;

    p->base.visible = 1;
    p->base.trackSection = -1;
    p->base.listIndex = -1;
    p->base.lightMode = 0;
    p->base.layer = 1;
    p->base.vtable = Trail_vtable;
    p->target = (Entity *)src;
    p->length = a2;
    p->colour = a3;
    x = src->base.position.x;
    y = src->base.position.y;
    z = src->base.position.z;
    if (p->offset.x != 0 || p->offset.y != 0 || p->offset.z != 0) {
        VecFx32 t;
        MTX_MultVec33(&p->offset, src->base.rotation.a, &t);
        x += t.x;
        y += t.y;
        z += t.z;
    }
    i = 0;
    pz = z >> 10;
    py = y >> 10;
    for (; i < 32; i++) {
        SetV((s32 *)&v, x >> 10, py, pz);
        CopyV(&p->points[i], &v);
    }
    p->head = 0;
    p->frameCounter = 0;
    {
        NameHash h;
        h.hash = NameHash_FromString(&h, data_02107f30);
        p->texture = AssetCache_Find((UnkStruct_02005138 *)gAssetCache, h);
    }
    if (p->texture == NULL) {
        NameHash h;
        s32 none;
        SetU((u32 *)&none, -1);
        h.hash = NameHash_FromString(&h, data_02107f38);
        p->texture = ((void * (*)(NameHash, const char *, u32, u32, u32))Texture_Load)(h, data_02107f48, 6, 0, none);
        Texture_Upload(p->texture);
    }
    if (pos != NULL) {
        CopyV(&p->offset, pos);
    } else {
        CopyV(&p->offset, &gVecZero);
    }
    return p;
}

s32 Trail_dtor(u8 *p0) {
    *(u32 *)p0 = (u32)Trail_vtable;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x1b0);
    if (t0 != 0) {
        AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)*(u32 *)((u8 *)&gAssetCache), (UnkStruct_020051b0_Obj *)t0);
    }
    *(u32 *)p0 = (u32)Drawable_vtable;
    RenderList_Remove((RenderList *)*(u32 *)((u8 *)&gRenderList), (Drawable *)p0);
    return (s32)p0;
}

s32 _ZdlPv();

s32 Trail_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)Trail_vtable;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x1b0);
    if (t0 != 0) {
        AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)*(u32 *)((u8 *)&gAssetCache), (UnkStruct_020051b0_Obj *)t0);
    }
    *(u32 *)p0 = (u32)Drawable_vtable;
    RenderList_Remove((RenderList *)*(u32 *)((u8 *)&gRenderList), (Drawable *)p0);
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset

// Trail_Reset main 0x0203c880: diff 2 bytes, 3 insns, 116/116 bytes, cc dsi/1.1, from src/w131/Trail_Reset.c 2026-12-13T14:09:01

#pragma thumb on

void Trail_Reset(Trail *p) {
    Entity *s = p->target;
    s32 x = s->position.x;
    s32 y = s->position.y;
    s32 z = s->position.z;
    s32 i;
    s32 sz, sy, sx;
    VecFx32 t;
    VecFx32 v;
    if (((s32 *)&p->offset)[0] != 0 || ((s32 *)&p->offset)[1] != 0 || ((s32 *)&p->offset)[2] != 0) {
        MTX_MultVec33((const VecFx32 *)((s32 *)&p->offset), (const fx32 *)((u8 *)&s->rotation), &t);
        x += t.x;
        y += t.y;
        z += t.z;
    }
    sz = z >> 10;
    i = 0;
    sy = y >> 10;
    sx = x >> 10;
    for (; i < 32; i++) {
        ((s32 *)&v)[0] = sx;
        ((s32 *)&v)[1] = sy;
        ((s32 *)&v)[2] = sz;
        p->points[i].x = v.x;
        p->points[i].y = v.y;
        p->points[i].z = v.z;
    }
    p->head = 0;
    p->frameCounter = 0;
}

#pragma thumb reset

