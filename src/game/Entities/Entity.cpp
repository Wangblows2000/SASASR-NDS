// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Entities/Entity.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Model/Model.h"
#include "game/Entities/EntityShadow.h"
#include "game/Loading/LoadingScreen.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_mtx33.h"

extern "C" void _ZdlPv(void *p);
extern "C" void *_Znwm(u32 size);

#pragma thumb on
void Entity_ctor(Entity *p)
{
    p->vtable = (const struct Entity_vtbl *)Entity_vtable;
    p->model = 0;
    p->id.hash = -1;
    p->unk_48 = 0;
    p->unk_4c = 0;
}

s32 Entity_dtor(u8 *p0) {
    *(u32 *)p0 = (u32)Entity_vtable;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4c);
    if (t0 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x4))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x4));
    }
    return (s32)p0;
}

s32 Entity_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)Entity_vtable;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4c);
    if (t0 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x4))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x4));
    }
    _ZdlPv(p0);
    return (s32)p0;
}

s32 Entity_dtorBase(u8 *p0) {
    *(u32 *)p0 = (u32)Entity_vtable;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4c);
    if (t0 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x4))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x4));
    }
    return (s32)p0;
}

static inline void SetV_0200ef1c(s32 *d, s32 x, s32 y, s32 z) {
    d[0] = x;
    d[1] = y;
    d[2] = z;
}

extern "C" BOOL Entity_Init(Entity *o) {
    VecFx32 z;
    VecFx32 s;

    o->unk_48 = 1;
    o->isActive = 1;
    SetV_0200ef1c((s32 *)&z, 0, 0, 0);
    o->position = z;
    SetV_0200ef1c((s32 *)&s, 0x1000, 0x1000, 0x1000);
    o->scale = s;
    MTX_Identity33_(o->rotation.a);
    return TRUE;
}

void Entity_BindModelTransform(u8 *p0) {
    *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x40) + 0x20) = (u32)((u8 *)p0 + 0x4);
    *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x40) + 0x24) = (u32)((u8 *)p0 + 0x10);
    *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x40) + 0x28) = (u32)((u8 *)p0 + 0x34);
}

void Entity_SetVisible(UnkStruct_0200ef70 *p, u8 v)
{
    p->b49 = v;
    if (p->a != NULL)
        p->a->unk_4 = v;
    if (p->c != NULL)
        p->c->unk_4 = v;
}

void Entity_CreateShadow(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x4c) == 0) {
        s32 t0 = (s32)_Znwm(0x54);
        s32 v1 = t0;
        if (t0 != 0) {
            s32 t2 = ((s32 (*)(...))EntityShadow_ctor)(t0, v1);
            v1 = t2;
        }
        *(u32 *)((u8 *)p0 + 0x4c) = v1;
        RenderList_Add(*(u32 *)((u8 *)&gRenderList), (u8 *)v1, 1);
    }
}

void Entity_LoadModel(UnkStruct_0200efb4 *p, NameHash h, s32 b, s32 c) {
    ((void (*)(UnkStruct_0200efb4 *, NameHash, s32, UnkObj_0200efb4 **, s32))Entity_CreateModel)(p, h, b, &p->f40, c);
    p->f40->f20 = p->f4;
    p->f40->f24 = p->f10;
    p->f40->f28 = p->f34;
}

#pragma thumb reset

