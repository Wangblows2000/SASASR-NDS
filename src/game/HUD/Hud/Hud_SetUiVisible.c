#include <nitro/types.h>

extern u8 gUiSceneManager[];

void UiSceneManager_ShowObject(void *, u32, s32);
void UiSceneManager_HideObject(void *, u32, s32);

#pragma thumb on

void Hud_SetUiVisible(void *unused, BOOL on)
{
    if (on) {
        UiSceneManager_ShowObject(gUiSceneManager, 0x635df977, 1);
        UiSceneManager_ShowObject(gUiSceneManager, 0x0b8b652e, 1);
        UiSceneManager_ShowObject(gUiSceneManager, 0x91081d04, 1);
        UiSceneManager_ShowObject(gUiSceneManager, 0xbc254e16, 1);
        UiSceneManager_ShowObject(gUiSceneManager, 0x9bcb8d2b, 1);
        UiSceneManager_ShowObject(gUiSceneManager, 0xcbcd81d2, 1);
        UiSceneManager_ShowObject(gUiSceneManager, 0x89d577e9, 1);
        UiSceneManager_ShowObject(gUiSceneManager, 0x635b0e5b, 1);
    } else {
        UiSceneManager_HideObject(gUiSceneManager, 0x635df977, 1);
        UiSceneManager_HideObject(gUiSceneManager, 0x0b8b652e, 1);
        UiSceneManager_HideObject(gUiSceneManager, 0xc60fe87a, 1);
        UiSceneManager_HideObject(gUiSceneManager, 0x91081d04, 1);
        UiSceneManager_HideObject(gUiSceneManager, 0xbc254e16, 1);
        UiSceneManager_HideObject(gUiSceneManager, 0x9bcb8d2b, 1);
        UiSceneManager_HideObject(gUiSceneManager, 0xcbcd81d2, 1);
        UiSceneManager_HideObject(gUiSceneManager, 0x89d577e9, 1);
        UiSceneManager_HideObject(gUiSceneManager, 0x635b0e5b, 1);
    }
}

#pragma thumb reset
