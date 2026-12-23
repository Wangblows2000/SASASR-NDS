// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/AllStar/ASFXProp.h"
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
#include "game/Items/Projectile.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Racer/Racer.h"
#include "libs/MSL/common/printf.h"
#include "libs/NitroSDK/std/std_string.h"

typedef struct UnkStruct_020051b0_AssetCache_Release UnkStruct_020051b0_AssetCache_Release;
typedef struct UnkStruct_020051b0_Obj UnkStruct_020051b0_Obj;
typedef struct UnkSub_0203b75c UnkSub_0203b75c;

struct UnkSub_0203b75c {
    u8 pad0[0x10];
    void *f10;
    u8 pad14[0x64];
    void *f78;
};

extern "C" void _ZdlPv(void *p);

/* 4-byte handle passed by value (CW spills it and loads through its address). */

static inline void SetV_0203b414(s32 *v, s32 x, s32 y, s32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline NameHash NoneH(void) { NameHash n; n.hash = -1; return n; }
#pragma thumb on

BOOL ASFXProp_Init(Obj_0203b414 *o, const ASFXPropParams *d)
{
    char buf[0x100];
    Names_0203b414 names;
    Vec_0203b414 sv;
    s32 i;

    ((void (*)(Obj_0203b414 *, const ASFXPropParams *))Entity_Init)(o, d);
    {
        u32 k = d->character;
        s32 s;
        o->f98 = k;
        s = sAsfxScales[k];
        SetV_0203b414((s32 *)&sv, s, s, s);
    }
    o->scale.x = sv.x;
    o->scale.y = sv.y;
    o->scale.z = sv.z;
    o->f50 = d->package;
    STD_CopyString(buf, d->name);
    if (d->modelData == NULL) {
        NameHash none;
        void *p;
        none.hash = -1;
        p = ((void * (*)(NameHash, const char *, u32, NameHash, u8, u8))ModelData_Load)(o->f50, buf, (u32)d->textures, none, 0, 0);
        o->f40 = (Model_0203b414 *)Model_Create(p);
        if (p != NULL) {
            AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)(*(void * *)&gAssetCache), (UnkStruct_020051b0_Obj *)p);
        }
    } else {
        o->f40 = (Model_0203b414 *)Model_Create(d->modelData);
    }
    Entity_BindModelTransform((u8 *)o);
    (*o->f40->f14)->fd = 1;
    o->f40->f2d = 0;
    names = kAsfxAnimNames;
    for (i = 0; i < 7; i++) {
        NameHash h;
        o->f54[i] = NULL;
        ((void (*)(char *, const char *, ...))sprintf)(buf, data_02107e3c, names.n[i]);
        h.hash = NameHash_FromString(&h, (const s8 *)buf);
        if (ResourceManager_HasResource((ResourceManager *)(*(void * *)&gResourceManager), o->f50, h)) {
            NameHash h2;
            NameHash none;
            h2.hash = NameHash_FromString(&h2, (const s8 *)buf);
            none.hash = -1;
            o->f54[i] = ModelAnim_Load(o->f50, h2, none, 1);
        }
    }
    if (o->f5c == NULL) {
        NameHash h;
        h.hash = NameHash_FromString(&h, (const s8 *)data_02107e4c);
        if (ResourceManager_HasResource((ResourceManager *)(*(void * *)&gResourceManager), o->f50, h)) {
            NameHash h2;
            NameHash none = NoneH();
            h2.hash = NameHash_FromString(&h2, (const s8 *)data_02107e4c);
            o->f5c = ModelAnim_Load(o->f50, h2, none, 1);
        }
    }
    Model_CreateAnimPlayer((u8 *)o->f40);
    if (o->f5c != NULL) {
        AnimPlayer_SetDefault((AnimPlayer *)o->f40->f10, (u32)o->f5c, 0x1000, 0);
    } else if (o->f58 != NULL) {
        AnimPlayer_SetDefault((AnimPlayer *)o->f40->f10, (u32)o->f58, 0x1000, 0);
    } else {
        AnimPlayer_SetDefault((AnimPlayer *)o->f40->f10, (u32)o->f54[0], 0x1000, 0);
    }
    for (i = 0; i < 7; i++) {
        NameHash h;
        o->f70[i] = NULL;
        ((void (*)(char *, const char *, ...))sprintf)(buf, data_02107e5c, names.n[i]);
        h.hash = NameHash_FromString(&h, (const s8 *)buf);
        if (ResourceManager_HasResource((ResourceManager *)(*(void * *)&gResourceManager), o->f50, h)) {
            NameHash h2;
            NameHash none;
            h2.hash = NameHash_FromString(&h2, (const s8 *)buf);
            none.hash = -1;
            o->f70[i] = ((void * (*)(NameHash, NameHash, NameHash))TexAnim_Load)(o->f50, h2, none);
        }
    }
    RenderList_Add((s32)(*(void * *)&gRenderList), (u8 *)o->f40, d->layer);
    return TRUE;
}

UnkStruct_0203b608 *ASFXProp_dtor(UnkStruct_0203b608 *p) {
    int i;
    p->vt = ASFXProp_vtable;
    for (i = 0; i < 7; i++) {
        if (p->f54[i] != NULL) {
            AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)*(void **)((u8 *)&gAssetCache), (UnkStruct_020051b0_Obj *)p->f54[i]);
        }
    }
    for (i = 0; i < 7; i++) {
        if (p->f70[i] != NULL) {
            AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)*(void **)((u8 *)&gAssetCache), (UnkStruct_020051b0_Obj *)p->f70[i]);
        }
    }
    RenderList_RemoveUnchecked((RenderList *)*(void **)((u8 *)&gRenderList), (Drawable *)p->f40);
    if (p->f40 != NULL) {
        p->f40->vt[1](p->f40);
    }
    p->f40 = (UnkObj_0203b608 *)NULL;
    Entity_dtorBase((u8 *)p);
    return p;
}

UnkStruct_0203b674 *ASFXProp_deletingDtor(UnkStruct_0203b674 *p) {
    int i;
    p->vt = ASFXProp_vtable;
    for (i = 0; i < 7; i++) {
        if (p->f54[i] != NULL) {
            AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)*(void **)((u8 *)&gAssetCache), (UnkStruct_020051b0_Obj *)p->f54[i]);
        }
    }
    for (i = 0; i < 7; i++) {
        if (p->f70[i] != NULL) {
            AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)*(void **)((u8 *)&gAssetCache), (UnkStruct_020051b0_Obj *)p->f70[i]);
        }
    }
    RenderList_RemoveUnchecked((RenderList *)*(void **)((u8 *)&gRenderList), (Drawable *)p->f40);
    if (p->f40 != NULL) {
        p->f40->vt[1](p->f40);
    }
    p->f40 = (UnkObj_0203b674 *)NULL;
    Entity_dtorBase((u8 *)p);
    _ZdlPv(p);
    return p;
}

struct UnkStruct_0203b6e8 {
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
    virtual void v14(int);
    u8 pad4[0x3c];
    Model *f40;
    u8 pad44[0x18];
    void *f5c;
    u8 pad60[0x34];
    u32 f94;
};

extern "C" {

void ASFXProp_Update(UnkStruct_0203b6e8 *p) {
    AnimPlayer *s = p->f40->animPlayer;
    if (s->current.mode == 2 && s->current.loops == 1) {
        switch (p->f94) {
        case 0:
        case 1:
            if (p->f5c != NULL) {
                break;
            }
            p->v14(0);
            break;
        case 3:
        case 4:
            ASFXProp_SetState((UnkStruct_0203b75c *)p, 2);
            break;
        case 2:
        default:
            p->v14(0);
            break;
        }
    }
    Model_UpdateAnims(p->f40);
}
}

void ASFXProp_SetVisible(u8 *p0, s32 p1) {
    s32 v0;
    if ((s32)p1 != 0) {
        s32 t1 = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x40) + 0x10);
        *(u32 *)((u8 *)t1 + 0x14) = 0;
        *(u32 *)((u8 *)t1 + 0x4) = 0;
        s32 t2 = *(u32 *)((u8 *)p0 + 0x40);
        *(u32 *)((u8 *)t2 + 0x78) = 0;
        v0 = t2;
    }
    ((s32 (*)(...))Entity_SetVisible)(p0, p1, v0);
}

struct UnkStruct_0203b75c {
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
    virtual void v14(int);
    u8 pad4[0x3c];
    UnkSub_0203b75c *f40;
    u8 pad44[0x10];
    void *snd[7];
    void *next[7];
    s32 f8c;
    void *f90;
    s32 f94;
    s32 f98;
};

extern "C" {

static inline void Start(UnkStruct_0203b75c *p, void *snd, int mode, int which) {
    void *n;
    if (snd != NULL) {
        ((void (*)(void *, void *, int, int, int, int))AnimPlayer_Play)(p->f40->f10, snd, mode, 0x1000, 0, 0);
        p->v14(1);
        n = p->next[which];
        if (n != NULL) {
            p->f8c = 0;
            p->f90 = n;
            p->f40->f78 = &p->f8c;
        }
    }
}

void ASFXProp_SetState(UnkStruct_0203b75c *p, int state) {
    void *s;
    switch (state) {
    case 0:
        s = p->snd[0];
        if (s == NULL) break;
        if (kAsfxOnTiming[p->f98].v == 1) Start(p, s, 2, 0);
        break;
    case 1:
        s = p->snd[0];
        if (s == NULL) break;
        if (kAsfxOnTiming[p->f98].v == 2) Start(p, s, 2, 0);
        break;
    case 5:
        s = p->snd[1];
        if (s != NULL) {
            if (kAsfxOffTiming[p->f98].v == 1) Start(p, s, 2, 1);
        } else {
            p->v14(0);
        }
        break;
    case 6:
        s = p->snd[1];
        if (s == NULL) break;
        if (kAsfxOffTiming[p->f98].v == 2) Start(p, s, 2, 1);
        break;
    case 2:
        s = p->snd[2];
        if (s != NULL) {
            Start(p, s, 1, 2);
        } else {
            p->v14(0);
        }
        break;
    case 3:
        Start(p, p->snd[3], 2, 3);
        break;
    case 4:
        Start(p, p->snd[4], 2, 4);
        break;
    case 7:
        s = p->snd[5];
        if (s != NULL) {
            if (p->f94 != 7) Start(p, s, 1, 5);
        } else {
            state = 2;
        }
        break;
    case 8:
        s = p->snd[6];
        if (s != NULL) {
            if (p->f94 != 8) Start(p, s, 1, 6);
        } else {
            state = 2;
        }
        break;
    }
    p->f94 = state;
}
}

void ASFXProp_GetTypeHash(u8 *p0) {
    if ((*(u32 *)sASFXPropTypeHashGuard & 1) == 0) {
        s32 t0 = NameHash_FromString(sASFXPropTypeHash, (const s8 *)data_02107d30);
        *(u32 *)sASFXPropTypeHash = t0;
        *(u32 *)sASFXPropTypeHashGuard = (*(u32 *)sASFXPropTypeHashGuard | 1);
    }
    *(u32 *)p0 = *(u32 *)sASFXPropTypeHash;
}

#pragma thumb reset

