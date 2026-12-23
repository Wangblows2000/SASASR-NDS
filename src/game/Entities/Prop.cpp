// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Entities/Prop.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Model/AnimPlayer.h"
#include "engine/Model/Model.h"
#include "engine/Model/ModelAnim.h"
#include "engine/Model/ModelData.h"
#include "engine/Model/TexAnim.h"
#include "engine/Resource/AssetCache.h"
#include "engine/Resource/ResourceManager.h"
#include "game/Entities/Entity.h"
#include "game/Entities/EntityManager.h"
#include "game/Items/Projectile.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Racer/Racer.h"
#include "libs/NitroSDK/std/std_string.h"

typedef struct UnkStruct_020051b0_AssetCache_Release UnkStruct_020051b0_AssetCache_Release;
typedef struct UnkStruct_020051b0_Obj UnkStruct_020051b0_Obj;

extern "C" void _ZdlPv(void *p);

#pragma thumb on

extern "C" {

BOOL Prop_Init(Prop *o, const PropParams *a)
{
    char buf[0x100];
    void *r;

    Entity_Init((Entity *)o);
    (*(UnkStruct_Handle4 *)&o->packageHash) = (*(UnkStruct_Handle4 *)&a->packageHash);
    o->startFrame = a->startFrame;
    STD_CopyString(buf, a->name);
    if (a->modelData == 0) {
        UnkStruct_Handle4 none0;
        none0.v = -1;
        r = ((void * (*)(UnkStruct_Handle4, char *, u32, UnkStruct_Handle4, u8, u8))ModelData_Load)((*(UnkStruct_Handle4 *)&o->packageHash), buf, a->unk_c, none0, 0, 0);
        o->base.model = (Model *)Model_Create(r);
        if (r != 0) {
            AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)(*(void * *)&gAssetCache), (UnkStruct_020051b0_Obj *)r);
        }
    } else {
        o->base.model = (Model *)Model_Create(a->modelData);
    }
    Entity_BindModelTransform((u8 *)o);
    ((char * (*)(char *, const char *))STD_ConcatenateString)(buf, data_02104f8c);
    {
        UnkStruct_Handle4 h1;
        UnkStruct_Handle4 h2;
        UnkStruct_Handle4 none;
        h1.v = NameHash_FromString(&h1, (const s8 *)buf);
        if (((BOOL (*)(u32, UnkStruct_Handle4, UnkStruct_Handle4))ResourceManager_HasResource)((*(u32 *)&gResourceManager), (*(UnkStruct_Handle4 *)&o->packageHash), h1)) {
            Model_CreateAnimPlayer((u8 *)o->base.model);
            none.v = -1;
            h2.v = NameHash_FromString(&h2, (const s8 *)buf);
            o->anim = (ModelAnim *)((u32 (*)(UnkStruct_Handle4, UnkStruct_Handle4, UnkStruct_Handle4, u32))ModelAnim_Load)((*(UnkStruct_Handle4 *)&o->packageHash), h2, none, 1);
            AnimPlayer_SetDefault(o->base.model->animPlayer, (u32)o->anim, 0x1000, 0);
            AnimPlayer_SetFrame((u8 *)o->base.model->animPlayer, o->startFrame);
        } else {
            o->anim = 0;
        }
    }
    STD_CopyString(buf, a->name);
    ((char * (*)(char *, const char *))STD_ConcatenateString)(buf, data_02104f94);
    {
        UnkStruct_Handle4 h3;
        UnkStruct_Handle4 h4;
        UnkStruct_Handle4 none;
        h3.v = NameHash_FromString(&h3, (const s8 *)buf);
        if (((BOOL (*)(u32, UnkStruct_Handle4, UnkStruct_Handle4))ResourceManager_HasResource)((*(u32 *)&gResourceManager), (*(UnkStruct_Handle4 *)&o->packageHash), h3)) {
            none.v = -1;
            h4.v = NameHash_FromString(&h4, (const s8 *)buf);
            r = TexAnim_Load((*(UnkStruct_Handle4 *)&o->packageHash), h4, none);
            o->texAnimState.frame = 0;
            o->texAnim = (TexAnim *)r;
            o->texAnimState.anim = (TexAnim *)r;
            o->base.model->texAnim = (TexAnimState *)&o->texAnimState.frame;
            o->texAnimState.frame = o->startFrame;
        } else {
            o->texAnim = 0;
        }
    }
    RenderList_Add((s32)(*(void * *)&gRenderList), (u8 *)o->base.model, a->renderLayer);
    o->hideWhenDone = a->hideWhenDone;
    return TRUE;
}

}

UnkStruct_0201f5a4 *Prop_dtor(UnkStruct_0201f5a4 *p) {
    p->vt = Prop_vtable;
    if (p->f5c != NULL) {
        AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)*(void **)((u8 *)&gAssetCache), (UnkStruct_020051b0_Obj *)p->f5c);
    }
    if (p->f60 != NULL) {
        AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)*(void **)((u8 *)&gAssetCache), (UnkStruct_020051b0_Obj *)p->f60);
    }
    RenderList_RemoveUnchecked((RenderList *)*(void **)((u8 *)&gRenderList), (Drawable *)p->f40);
    if (p->f40 != NULL) {
        p->f40->vt[1](p->f40);
    }
    p->f40 = (UnkObj_0201f5a4 *)NULL;
    Entity_dtorBase((u8 *)p);
    return p;
}

UnkStruct_0201f5a4 *Prop_deletingDtor(UnkStruct_0201f5a4 *p) {
    p->vt = Prop_vtable;
    if (p->f5c != NULL) {
        AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)*(void **)((u8 *)&gAssetCache), (UnkStruct_020051b0_Obj *)p->f5c);
    }
    if (p->f60 != NULL) {
        AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)*(void **)((u8 *)&gAssetCache), (UnkStruct_020051b0_Obj *)p->f60);
    }
    RenderList_RemoveUnchecked((RenderList *)*(void **)((u8 *)&gRenderList), (Drawable *)p->f40);
    if (p->f40 != NULL) {
        p->f40->vt[1](p->f40);
    }
    p->f40 = (UnkObj_0201f5a4 *)NULL;
    Entity_dtorBase((u8 *)p);
    _ZdlPv(p);
    return p;
}

struct UnkStruct_0201f654 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(s32);
    u8 pad4[0x3c];
    Model *f40;
    u8 pad44[0x10];
    u8 f54;
    u8 pad55[3];
    s32 f58;
    s32 f5c;
    u8 pad60[4];
    s32 f64;
};

extern "C" {

void Prop_Update(UnkStruct_0201f654 *p) {
    if (Entity_GetTrackSection((u8 *)p) != -1 && (*(u8 **)((u8 *)&gRenderList) + Entity_GetTrackSection((u8 *)p))[0x2018] == 0) {
        if (p->f5c != 0) {
            AnimPlayer_SetFrame((u8 *)p->f40->animPlayer, p->f58);
        }
        p->f64 = p->f58;
    }
    if (p->f54 != 0 && p->f40->animPlayer->current.loops == 1) {
        p->v14(0);
    }
    Model_UpdateAnims(p->f40);
}

}

void Prop_SetVisible(u8 *p0, s32 p1) {
    if ((s32)p1 != 0) {
        if (*(u8 *)((u8 *)p0 + 0x49) == 0) {
            if (*(u32 *)((u8 *)p0 + 0x5c) != 0) {
                s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x40) + 0x10);
                *(u32 *)((u8 *)t0 + 0x14) = 0;
                *(u32 *)((u8 *)t0 + 0x4) = 0;
                AnimPlayer_SetFrame((u8 *)*(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x40) + 0x10), *(u32 *)((u8 *)p0 + 0x58));
            }
            *(u32 *)((u8 *)p0 + 0x64) = *(u32 *)((u8 *)p0 + 0x58);
        }
    }
    ((s32 (*)(...))Entity_SetVisible)(p0, p1);
}

void Prop_GetTypeHash(u8 *p0) {
    if ((*(u32 *)sPropTypeHashGuard & 1) == 0) {
        s32 t0 = NameHash_FromString(sPropTypeHash, (const s8 *)data_02104f40);
        *(u32 *)sPropTypeHash = t0;
        *(u32 *)sPropTypeHashGuard = (*(u32 *)sPropTypeHashGuard | 1);
    }
    *(u32 *)p0 = *(u32 *)sPropTypeHash;
}

#pragma thumb reset

