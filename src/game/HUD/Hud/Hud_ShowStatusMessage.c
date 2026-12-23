// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiSceneManager[];
BOOL UiSceneManager_IsAnimFinished(void *a, u32 b);
void UiSceneManager_SetText(void *a, u32 b, u32 c);
void UiSceneManager_PlayAnim(void *a, u32 b, u32 c, u32 d, u32 e, u32 f);

BOOL Hud_ShowStatusMessage(void *self, u32 a, u32 b) {
    if (UiSceneManager_IsAnimFinished(gUiSceneManager, 0x635df977)) {
        UiSceneManager_SetText(gUiSceneManager, 0x1ae50aec, a);
        UiSceneManager_SetText(gUiSceneManager, 0xeaf3bad1, b);
        UiSceneManager_PlayAnim(gUiSceneManager, 0x635df977, 0x87ea5032, 0xd5af5591, 0, 1);
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
