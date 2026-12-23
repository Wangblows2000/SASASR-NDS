// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkStruct_0200711c_Child {
    virtual void f0();
    virtual void f1();
};

struct UnkStruct_0200711c {
    void *vtbl;
    u8 unk4[0x14];
    u8 unk18[4];
    u32 unk1C;
    u32 unk20;
    u8 unk24[0x1c];
    s32 numChildren;
    u32 unk44;
    UnkStruct_0200711c_Child **children;
};

extern "C" {
extern u8 Hud_vtable[];
extern u8 Drawable_vtable[];
extern u32 gHudRainbow;
extern u32 gHudWinStars;
extern u32 gHudBoostLines;
extern u8 gUiSceneManager[];
extern u8 gUiPackageManager[];
extern u32 gRenderList;
void BgScreen_UnloadVram(u32 a);
void BgScreen_Unload(u32 a);
void UiSceneManager_UnloadScene(void *a, u32 hash);
void UiPackageManager_Unload(void *a, void *b);
void _ZdaPv(void *p);
void RenderList_Remove(u32 a, void *p);
void _ZdlPv(void *p);
}

extern "C" UnkStruct_0200711c *Hud_deletingDtor(UnkStruct_0200711c *self) {
    s32 i;
    self->vtbl = Hud_vtable;
    BgScreen_UnloadVram(self->unk1C);
    BgScreen_UnloadVram(self->unk20);
    BgScreen_Unload(self->unk1C);
    BgScreen_Unload(self->unk20);
    gHudRainbow = 0;
    gHudWinStars = 0;
    gHudBoostLines = 0;
    for (i = 0; i < self->numChildren; i++) {
        if (self->children[i] != 0) {
            self->children[i]->f1();
        }
    }
    self->numChildren = 0;
    UiSceneManager_UnloadScene(gUiSceneManager, 0x81b5abbd);
    UiPackageManager_Unload(gUiPackageManager, self->unk18);
    _ZdaPv(self->children);
    self->children = 0;
    self->vtbl = Drawable_vtable;
    RenderList_Remove(gRenderList, self);
    _ZdlPv(self);
    return self;
}

#pragma thumb reset
