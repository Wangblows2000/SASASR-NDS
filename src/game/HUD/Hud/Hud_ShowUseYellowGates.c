#include <nitro/types.h>

extern u8 gUiSceneManager[];
void UiSceneManager_SetText(void *a, u32 b, u32 c);
void UiSceneManager_PlayAnim(void *a, u32 b, u32 c, u32 d, s32 e, s32 f);

#pragma thumb on
void Hud_ShowUseYellowGates(void) {
    void *p = gUiSceneManager;
    UiSceneManager_SetText(p, 0xa85c06c6, 0x12c14a32);
    UiSceneManager_PlayAnim(p, 0x0a443f70, 0x3e3460a8, 0xf5fda6b0, 0, 1);
}
#pragma thumb reset
