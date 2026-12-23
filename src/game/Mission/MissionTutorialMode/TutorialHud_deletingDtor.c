/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 TutorialHud_vtable[];
extern u8 gUiSceneManager[];
s32 UiSceneManager_UnloadScene();
extern u8 gUiPackageManager[];
s32 UiPackageManager_Unload();
extern u8 Drawable_vtable[];
extern u8 gRenderList[];
s32 RenderList_Remove();
s32 _ZdlPv();

s32 TutorialHud_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)TutorialHud_vtable;
    if (*(u32 *)((u8 *)p0 + 0x10) != 0) {
        UiSceneManager_UnloadScene(gUiSceneManager, 0xcf9c784e);
        UiPackageManager_Unload(gUiPackageManager, ((u8 *)p0 + 0x10));
        *(u32 *)((u8 *)p0 + 0x10) = 0;
    }
    *(u32 *)p0 = (u32)Drawable_vtable;
    RenderList_Remove(*(u32 *)gRenderList, p0);
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset
