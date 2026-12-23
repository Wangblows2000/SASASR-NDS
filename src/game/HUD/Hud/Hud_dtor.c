// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_0200707c_Obj UnkStruct_0200707c_Obj;

typedef struct UnkStruct_0200707c_Vtbl {
    void *unk0;
    void (*dtor)(UnkStruct_0200707c_Obj *self);
} UnkStruct_0200707c_Vtbl;

struct UnkStruct_0200707c_Obj {
    UnkStruct_0200707c_Vtbl *vtbl;
};

typedef struct UnkStruct_0200707c {
    void *vtbl;
    u8 unk4[0x14];
    u8 unk18[4];
    void *unk1C;
    void *unk20;
    u8 unk24[0x1c];
    s32 count;
    u32 unk44;
    UnkStruct_0200707c_Obj **objs;
} UnkStruct_0200707c;

extern u8 Hud_vtable[];
extern u8 Drawable_vtable[];
extern u32 gHudBoostLines;
extern u32 gHudRainbow;
extern u32 gHudWinStars;
extern u8 gUiSceneManager[];
extern u8 gUiPackageManager[];
extern u32 gRenderList;
void BgScreen_UnloadVram(void *p);
void BgScreen_Unload(void *p);
void UiSceneManager_UnloadScene(void *a, u32 b);
void UiPackageManager_Unload(void *a, void *b);
void _ZdaPv(void *p);
void RenderList_Remove(u32 a, void *b);

UnkStruct_0200707c *Hud_dtor(UnkStruct_0200707c *self) {
    s32 i;

    self->vtbl = Hud_vtable;
    BgScreen_UnloadVram(self->unk1C);
    BgScreen_UnloadVram(self->unk20);
    BgScreen_Unload(self->unk1C);
    BgScreen_Unload(self->unk20);
    gHudRainbow = 0;
    gHudWinStars = 0;
    gHudBoostLines = 0;
    for (i = 0; i < self->count; i++) {
        UnkStruct_0200707c_Obj *o = self->objs[i];
        if (o != NULL) {
            o->vtbl->dtor(o);
        }
    }
    self->count = 0;
    UiSceneManager_UnloadScene(gUiSceneManager, 0x81b5abbd);
    UiPackageManager_Unload(gUiPackageManager, self->unk18);
    _ZdaPv(self->objs);
    self->objs = NULL;
    self->vtbl = Drawable_vtable;
    RenderList_Remove(gRenderList, self);
    return self;
}

#pragma thumb reset
