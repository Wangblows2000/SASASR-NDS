// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Network/SignalStrengthIcon.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Sprite/Sprite.h"
#include "engine/Sprite/SpriteLoader.h"
#include "engine/Sprite/SpriteRenderer.h"
#include "game/Entities/EntityManager.h"
#include "game/HUD/Hud.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Network/NetManager.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct UnkObj_0203f1b8 UnkObj_0203f1b8;

extern "C" void _ZdlPv(void *p);

#pragma thumb on

struct UnkStruct_0200e114_Obj {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6(u32 a);
    u8 unk4[0xc];
    fx32 x;
    fx32 y;
    u8 unk18[8];
    u32 unk20;
    u32 unk24;
};

struct UnkStruct_0200e114_SignalStrengthIcon_ctor {
    void *vtbl;
    u8 unk4;
    s32 unk8;
    s16 unkC;
    u8 unkE;
    u8 unkF;
    UnkStruct_0200e114_Obj *obj;
};

static inline void SetPos_0200e114(UnkStruct_0200e114_Obj *o, fx32 x, fx32 y) {
    o->x = x;
    o->y = y;
}

extern "C" UnkStruct_0200e114_SignalStrengthIcon_ctor *SignalStrengthIcon_ctor(UnkStruct_0200e114_SignalStrengthIcon_ctor *self) {
    self->unk4 = 1;
    self->unk8 = -1;
    self->unkC = -1;
    self->unkE = 0;
    self->vtbl = SignalStrengthIcon_vtable;
    self->unkF = 1;
    self->obj = 0;
    if (NetManager_GetLinkType((u8 *)(*(u32 *)data_027e018c)) != 3) {
        UnkStruct_Handle4 h;
        h.v = NameHash_FromString(&h, (const s8 *)data_02103c9c);
        self->obj = ((UnkStruct_0200e114_Obj * (*)(const char *, UnkStruct_Handle4, u32))AnimatedSprite_Load)(data_02103cbc, h, 1);
    } else {
        UnkStruct_Handle4 h2;
        h2.v = NameHash_FromString(&h2, (const s8 *)data_02103cec);
        self->obj = ((UnkStruct_0200e114_Obj * (*)(const char *, UnkStruct_Handle4, u32))AnimatedSprite_Load)(data_02103d08, h2, 1);
    }
    Sprite_SetCell((u8 *)self->obj, 0);
    self->obj->f6(0);
    SetPos_0200e114(self->obj, 0xf5000, 0x9000);
    self->obj->unk24 = 0;
    self->obj->unk20 = 0;
    self->obj->f2();
    RenderList_Add((s32)gRenderList, (u8 *)self, 3);
    return self;
}

UnkStruct_0200e1c4 *SignalStrengthIcon_dtor(UnkStruct_0200e1c4 *p) {
    p->vt = SignalStrengthIcon_vtable;
    SpriteRenderer_ClearOam();
    if (p->f10 != NULL) {
        p->f10->f28 = 0;
        p->f10->vt[3](p->f10);
        AnimatedSprite_Unload((UnkObj_0203f1b8 *)p->f10);
        p->f10 = (UnkObj_0200e1c4 *)NULL;
    }
    p->vt = Drawable_vtable;
    RenderList_Remove((RenderList *)*(void **)((u8 *)&gRenderList), (Drawable *)p);

    return p;
}

UnkStruct_0200e20c *SignalStrengthIcon_deletingDtor(UnkStruct_0200e20c *p) {
    p->vt = SignalStrengthIcon_vtable;
    SpriteRenderer_ClearOam();
    if (p->f10 != NULL) {
        p->f10->f28 = 0;
        p->f10->vt[3](p->f10);
        AnimatedSprite_Unload((UnkObj_0203f1b8 *)p->f10);
        p->f10 = (UnkObj_0200e20c *)NULL;
    }
    p->vt = Drawable_vtable;
    RenderList_Remove((RenderList *)*(void **)((u8 *)&gRenderList), (Drawable *)p);
    _ZdlPv(p);
    return p;
}

#pragma thumb reset

