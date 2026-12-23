#include <nitro/types.h>
#include "game/Entities/BoostPad.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Model/TexAnim.h"
#include "engine/Resource/AssetCache.h"
#include "game/Entities/Entity.h"
#include "game/Items/Projectile.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "game/types.h"

typedef struct UnkStruct_020051b0_AssetCache_Release UnkStruct_020051b0_AssetCache_Release;
typedef struct UnkStruct_020051b0_Obj UnkStruct_020051b0_Obj;
typedef struct UnkStruct_0200e2c0_Glob UnkStruct_0200e2c0_Glob;

struct UnkStruct_0200e2c0_Glob {
    void *unk0;
    u32 unk4;
    void *unk8;
};

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

static inline NameHash Hash_0200e2c0(const char *str) {
    NameHash h;
    h.hash = NameHash_FromString(&h, str);
    return h;
}

static inline NameHash Make_0200e2c0(u32 v) {
    NameHash h;
    h.hash = v;
    return h;
}

BOOL BoostPad_Init(UnkStruct_0200e2c0 *s) {
    s->unk50 = 0;
    Entity_Init((Entity *)s);
    Entity_LoadModel((UnkStruct_0200efb4 *)s, Hash_0200e2c0(data_02103d8c), (s32)data_02103d94, 1);
    Race_AddBoostPad((u8 *)gRace, (s32)s);
    if ((*(UnkStruct_0200e2c0_Glob *)sBoostPadTexAnim).unk0 == NULL) {
        void *p = ((void * (*)(NameHash, NameHash, NameHash))TexAnim_Load)(Hash_0200e2c0(data_02103d8c), Hash_0200e2c0(data_02103da0), Make_0200e2c0(-1));
        (*(UnkStruct_0200e2c0_Glob *)sBoostPadTexAnim).unk0 = p;
        (*(UnkStruct_0200e2c0_Glob *)sBoostPadTexAnim).unk4 = 0;
        (*(UnkStruct_0200e2c0_Glob *)sBoostPadTexAnim).unk8 = p;
        s->unk40->unk78 = sBoostPadTexAnimState;
        s->unk58 = 1;
    } else {
        s->unk58 = 0;
    }
    RenderList_Add((s32)gRenderList, (u8 *)s->unk40, 1);
    s->unk40->unk44 = 0x133;
    return TRUE;
}

s32 BoostPad_dtor(u8 *p0) {
    *(u32 *)p0 = (u32)BoostPad_vtable;
    s32 t0 = *(u32 *)sBoostPadTexAnim;
    if (t0 != 0) {
        if (*(u8 *)((u8 *)p0 + 0x58) != 0) {
            if (t0 != 0) {
                AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)*(u32 *)((u8 *)&gAssetCache), (UnkStruct_020051b0_Obj *)t0);
            }
            *(u32 *)sBoostPadTexAnim = 0;
        }
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x40);
    if (t1 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t1 + 0x4))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x4));
    }
    *(u32 *)((u8 *)p0 + 0x40) = 0;
    Entity_dtorBase(p0);
    return (s32)p0;
}

s32 _ZdlPv();

s32 BoostPad_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)BoostPad_vtable;
    s32 t0 = *(u32 *)sBoostPadTexAnim;
    if (t0 != 0) {
        if (*(u8 *)((u8 *)p0 + 0x58) != 0) {
            if (t0 != 0) {
                AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)*(u32 *)((u8 *)&gAssetCache), (UnkStruct_020051b0_Obj *)t0);
            }
            *(u32 *)sBoostPadTexAnim = 0;
        }
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x40);
    if (t1 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t1 + 0x4))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x4));
    }
    *(u32 *)((u8 *)p0 + 0x40) = 0;
    Entity_dtorBase(p0);
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset

static inline void Set(u32 *d, u32 v)
{
    *d = v;
}

static inline void SetScale(BoostPad *p, const VecFx32 *v)
{
    p->base.scale.x = v->x;
    p->base.scale.y = v->y;
    p->base.scale.z = v->z;
}

#pragma thumb on
BOOL BoostPad_PostInit(BoostPad *p)
{
    VecFx32 v;
    Set((u32 *)&v.x, 0x1000);
    Set((u32 *)&v.y, 0x1000);
    Set((u32 *)&v.z, 0x1000);
    SetScale(p, &v);
    BoostPad_PlaceOnTrack(p);
    return TRUE;
}
#pragma thumb reset

