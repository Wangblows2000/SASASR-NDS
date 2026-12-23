#include <nitro/types.h>
#include "game/Items/Projectile.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Graphics/Trail.h"
#include "engine/Model/Model.h"
#include "engine/Model/ModelData.h"
#include "engine/Resource/AssetCache.h"
#include "game/Entities/Entity.h"
#include "game/HUD/HudMinimap.h"
#include "game/HUD/MinimapItem.h"
#include "game/Loading/LoadingScreen.h"

typedef struct UnkStruct_020051b0_AssetCache_Release UnkStruct_020051b0_AssetCache_Release;

void *_Znwm(u32 size);

#pragma thumb on

static inline NameHash MkHash_0201c954(const char *s)
{
    NameHash h;
    h.hash = NameHash_FromString(&h, s);
    return h;
}

static inline NameHash NoneH_0201c954(void)
{
    NameHash h;
    h.hash = -1;
    return h;
}

static inline NameHash NoneH2_0201c954(void)
{
    return NoneH_0201c954();
}

static inline void *Load_0201c954(const char *h, const char *n)
{
    return ((void * (*)(NameHash, const char *, u32, NameHash, u8, u8))ModelData_Load)(MkHash_0201c954(h), n, 0, NoneH2_0201c954(), 0, 0);
}

BOOL Projectile_Init(Projectile *o)
{
    void *res[14];
    s32 i;
    void *p;

    Entity_Init((Entity *)o);
    res[0] = ((void * (*)(NameHash, const char *, u32, NameHash, u8, u8))ModelData_Load)(MkHash_0201c954(data_02104e48), data_02104e54, 0, NoneH_0201c954(), 0, 0);
    res[1] = Load_0201c954(data_02104e48, data_02104e5c);
    res[2] = Load_0201c954(data_02104e48, data_02104e64);
    res[3] = Load_0201c954(data_02104e48, data_02104e6c);
    res[4] = Load_0201c954(data_02104e48, data_02104e74);
    res[5] = Load_0201c954(data_02104e48, data_02104e7c);
    res[6] = Load_0201c954(data_02104e48, data_02104e84);
    res[7] = Load_0201c954(data_02104e8c, data_02104e9c);
    res[8] = Load_0201c954(data_02104e8c, data_02104ea4);
    res[9] = Load_0201c954(data_02104e48, data_02104eac);
    res[10] = Load_0201c954(data_02104e48, data_02104ebc);
    res[11] = Load_0201c954(data_02104e48, data_02104ec4);
    res[12] = Load_0201c954(data_02104e48, data_02104ecc);
    res[13] = Load_0201c954(data_02104e48, data_02104ed8);
    o->base.model = ((Model * (*)(void **, s32))Model_CreateWithLods)(res, 14);
    o->base.model->currentLod = 0;
    RenderList_Add((s32)(*(void * *)&gRenderList), (u8 *)o->base.model, 1);
    o->base.model->drawRange = 0xcd;
    o->base.model->autoLod = 0;
    Entity_BindModelTransform((u8 *)o);
    for (i = 0; i < 14; i++) {
        if (res[i] != 0) {
            AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)gAssetCache, res[i]);
        }
    }
    o->textureAnim = 0;
    MinimapItem_Init((MinimapItem *)o->unk_70, 4, (s32)o, (s32)data_02104ee4);
    ((void (*)(void *, s32))MinimapItem_SetCell)(o->unk_70, 0);
    o->unk_70[0] = 0;
    if ((*(void * *)&gMinimap) != 0) {
        Minimap_AddItem((*(void * *)&gMinimap), o->unk_70);
    }
    p = _Znwm(0x1b4);
    if (p != 0) {
        p = Trail_ctor(p, o, 0x1f, 0x309f, 0);
    }
    o->trail = p;
    RenderList_Add((s32)(*(void * *)&gRenderList), p, 1);
    o->speed = 0x14000;
    o->owner = 0;
    o->kind = 5;
    return TRUE;
}

#pragma thumb reset
