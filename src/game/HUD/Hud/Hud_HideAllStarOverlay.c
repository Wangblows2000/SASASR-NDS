// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

extern u8 gUiSceneManager[];
void UiSceneManager_JumpToLabel(void *a, u32 b, u32 c, s32 d);

#pragma thumb on
void Hud_HideAllStarOverlay(void) {
    UiSceneManager_JumpToLabel(gUiSceneManager, 0xcbcd81d2, 0x5e391a57, 1);
    UiSceneManager_JumpToLabel(gUiSceneManager, 0x89d577e9, 0x5e391a57, 1);
}
#pragma thumb reset
