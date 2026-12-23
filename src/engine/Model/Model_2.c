#include <nitro/types.h>
#include "engine/Model/Model.h"
#include "engine/Graphics/Display.h"
#include "engine/Graphics/G3dState.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Graphics/Ui/UiDevice.h"
#include "engine/Model/AnimPlayer.h"
#include "engine/Model/ModelData.h"
#include "engine/Resource/AssetCache.h"
#include "game/HUD/Hud.h"
#include "game/Items/Projectile.h"
#include "game/Loading/LoadingScreen.h"
#include "game/types.h"
#include "libs/NitroSDK/mi/mi_dma_gxcommand.h"
#include "libs/NitroSDK/mi/mi_memory.h"

typedef struct UnkStruct_020051b0_AssetCache_Release UnkStruct_020051b0_AssetCache_Release;
typedef struct UnkStruct_020051b0_Obj UnkStruct_020051b0_Obj;
typedef struct UnkStruct_027e011c_020397e8 UnkStruct_027e011c_020397e8;

struct UnkStruct_027e011c_020397e8 {
    u8 pad0[0x2c];
    s32 f2c;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3c;
    s32 f40;
};

static inline void VecSet(s32 *a, s32 x, s32 y, s32 z)
{
    a[0] = x;
    a[1] = y;
    a[2] = z;
}

#pragma thumb on
void Model_DrawAsync(UnkStruct_020397e8 *o)
{
    VecFx32 s;
    s32 sh = *(s32 *)(o->f14[o->f18].m->f20 + 4);
    VecFx32 *v = o->f28;
    VecSet((s32 *)&s, v->x << sh, v->y << sh, v->z << sh);
    (*(UnkStruct_027e011c_020397e8 *)&data_027e011c).f38 = s.x >> 3;
    (*(UnkStruct_027e011c_020397e8 *)&data_027e011c).f3c = s.y >> 3;
    (*(UnkStruct_027e011c_020397e8 *)&data_027e011c).f40 = s.z >> 3;
    MI_Copy36B(o->f24, data_027e0124);
    {
        VecFx32 *p = o->f20;
        s32 y = p->y;
        s32 z = p->z;
        (*(UnkStruct_027e011c_020397e8 *)&data_027e011c).f2c = p->x >> 3;
        (*(UnkStruct_027e011c_020397e8 *)&data_027e011c).f30 = y >> 3;
        (*(UnkStruct_027e011c_020397e8 *)&data_027e011c).f34 = z >> 3;
    }
    G3dState_Flush();
    {
        u8 *b = o->f14[o->f18].m->f20;
        MI_SendGXCommandAsyncFast((*(u32 *)GXi_DmaId), (u32)(b + 0x4bc), *(u32 *)(b + 0x4b8), ((void (*)(void *))Model_OnDrawAsyncDone), 0);
    }
}

void Model_OnDrawAsyncDone(void) {
    ((s32 (*)())RenderList_OnAsyncDrawDone)(*(u32 *)((u8 *)&gRenderList));
}

extern void _ZdlPv(void *p);
extern void _ZdaPv(void *p);

Model *Model_dtor(Model *self) {
    void *p;
    s32 i;
    self->vtable = Model_vtable;
    p = self->animPlayer;
    if (p != 0) {
        ((void (*)(void *))AnimPlayer_dtor)(p);
        _ZdlPv(p);
    }
    for (i = 0; i < self->numLods; i++) {
        if (self->lods[i].data != 0) AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)gAssetCache, (UnkStruct_020051b0_Obj *)self->lods[i].data);
    }
    _ZdaPv(self->lods);
    self->vtable = Drawable_vtable;
    RenderList_Remove(gRenderList, (Drawable *)self);
    return self;
}

Model *Model_deletingDtor(Model *self) {
    void *p;
    s32 i;
    self->vtable = Model_vtable;
    p = self->animPlayer;
    if (p != 0) {
        ((void (*)(void *))AnimPlayer_dtor)(p);
        _ZdlPv(p);
    }
    for (i = 0; i < self->numLods; i++) {
        if (self->lods[i].data != 0) AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)gAssetCache, (UnkStruct_020051b0_Obj *)self->lods[i].data);
    }
    _ZdaPv(self->lods);
    self->vtable = Drawable_vtable;
    RenderList_Remove(gRenderList, (Drawable *)self);
    _ZdlPv(self);
    return self;
}

#pragma thumb reset

static inline void VSet(s32 *v, s32 x, s32 y, s32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void VShl(s32 *r, const s32 *a, u32 n)
{
    VSet(r, a[0] << n, a[1] << n, a[2] << n);
}

static inline void VAdd(VecFx32 *a, const VecFx32 *b)
{
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

#pragma thumb on
void Model_GetBoundingBox(UnkStruct_02039958 *o, VecFx32 *pos, VecFx32 *size)
{
    VecFx32 t2, t1, t4, t3;
    u32 sh;
    s16 a, b, c, d, e, f;
    ModelData_GetPackedBounds(*o->f14, &sh, &a, &b, &c, &d, &e, &f);
    {
        int s = sh;
        VSet((s32 *)&t1, a, b, c);
        VShl((s32 *)&t2, (s32 *)&t1, s);
        pos->x = t2.x;
        pos->y = t2.y;
        pos->z = t2.z;
        s = sh;
        VSet((s32 *)&t3, d, e, f);
        VShl((s32 *)&t4, (s32 *)&t3, s);
        size->x = t4.x;
        size->y = t4.y;
        size->z = t4.z;
    }
    VAdd(size, pos);
}

void Model_AttachAnim(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)((s32)p0 + (*(u32 *)((u8 *)p0 + 0x74) << 2)) + 0x6c) = p1;
    *(u32 *)((u8 *)p0 + 0x74) = (*(u32 *)((u8 *)p0 + 0x74) + 0x1);
}

void Model_DetachAnim(Model *self, void *item) {
    s32 i;
    s32 n = self->numAnims;
    for (i = 0; i < n; i++) {
        if (self->anims[i] == item) {
            s32 last = n - 1; self->anims[i] = self->anims[last];
            self->numAnims--;
            return;
        }
    }
}

s32 Model_unk_02039a34(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x2c) != 0) {
        return *(u32 *)((u8 *)p0 + 0x20);
    }
    return 0;
}

#pragma thumb reset

