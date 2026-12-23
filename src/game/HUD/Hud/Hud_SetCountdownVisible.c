/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiSceneManager[];
s32 UiSceneManager_ShowObject();
s32 UiSceneManager_HideObject();

void Hud_SetCountdownVisible(s32 p0, s32 p1) {
    if ((s32)p1 != 0) {
        UiSceneManager_ShowObject(gUiSceneManager, 0x5470613e, 1);
        return;
    }
    UiSceneManager_HideObject(gUiSceneManager, 0x5470613e, 1);
}

#pragma thumb reset
