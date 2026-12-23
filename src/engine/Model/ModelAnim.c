#include <nitro/types.h>
#include "engine/Model/ModelAnim.h"
#include "engine/Core/NameHash.h"
#include "engine/Model/ModelData.h"
#include "engine/Resource/AssetCache.h"
#include "engine/Resource/ResourceManager.h"
#include "game/Items/Projectile.h"
#include "game/Racer/Racer.h"

void *_Znwm(u32);

#pragma thumb on

static inline void Ctor_020030d0(Obj_020030d0 *p, NameHash id)
{
    p->f4 = id.hash;
    p->f8 = 0;
    p->vt = ModelAnim_vtable;
    p->f10.hash = -1;
    p->f14.hash = -1;
}

Obj_020030d0 *ModelAnim_Load(NameHash a, NameHash b, NameHash id, BOOL flag)
{
    Obj_020030d0 *p;
    MapItemTransform *r;

    if (id.hash == -1) {
        id.hash = a.hash + b.hash;
    }
    p = (Obj_020030d0 *)AssetCache_Find((UnkStruct_02005138 *)gAssetCache, id);
    if (p != NULL) {
        return p;
    }
    p = _Znwm(sizeof(Obj_020030d0));
    if (p != NULL) {
        Ctor_020030d0(p, id);
    }
    p->f10 = a;
    p->f14 = b;
    p->f18 = (flag == FALSE);
    if (flag) {
        r = ResourceManager_GetResource(gResourceManager, a, b);
        p->fc = r;
        p->f1c = -1;
        p->f20 = ((u8 *)&r->offsetY) + r->offsetX * 0x48;
        p->f24 = *(s32 *)p->f20;
        p->f20 += 4;
        p->f28 = (u8 *)(((u32)p->f20 + p->f24 + 3) & ~3);
        p->f2c = *(s32 *)p->f28;
        p->f28 += 4;
        p->f30 = p->f28 + p->f2c * 4;
        p->f34 = *(s32 *)p->f30;
        p->f30 += 4;
    } else {
        p->fc = NULL;
        p->f1c = ResourceManager_GetFileSize(gResourceManager, a, b);
    }
    AssetCache_Add((UnkStruct_020050b4 *)gAssetCache, (ModelData *)p);
    return p;
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

u32 ModelAnim_LoadIfPresent(NameHash a, NameHash b, NameHash c, u32 d) {
    if (ResourceManager_HasResource(gResourceManager, a, b)) {
        return (u32)ModelAnim_Load(a, b, c, d);
    }
    return 0;
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

ModelAnim *ModelAnim_dtor(ModelAnim *self) {
    self->unk_0 = ModelAnim_vtable;
    if (self->isStreamed == 0) {
        ResourceManager_ReleaseResource(gResourceManager, self->package, self->name);
    }

    return self;
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

void _ZdlPv(void *p);

ModelAnim *ModelAnim_deletingDtor(ModelAnim *self) {
    self->unk_0 = ModelAnim_vtable;
    if (self->isStreamed == 0) {
        ResourceManager_ReleaseResource(gResourceManager, self->package, self->name);
    }
    _ZdlPv(self);
    return self;
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

void ModelAnim_ReadInto(ModelAnim *self, UnkStruct_02003250_Data *d, u32 c) {
    ResourceManager_ReadResource(gResourceManager, self->package, self->name, d, c, 0);
    self->data = (ModelAnimFile *)d;
    self->rotKeys = d->unkC + d->unk8 * 0x48;
    self->numRotKeys = *(u32 *)self->rotKeys;
    self->rotKeys += 4;
    self->transKeys = (u32 *)(((u32)(self->rotKeys + self->numRotKeys) + 3) & ~3);
    self->numTransKeys = *self->transKeys;
    self->transKeys++;
    self->scaleKeys = self->transKeys + self->numTransKeys;
    self->numScaleKeys = *self->scaleKeys;
    self->scaleKeys++;
}

void ModelAnim_ClearData(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0xc) = 0;
}

#pragma thumb reset

