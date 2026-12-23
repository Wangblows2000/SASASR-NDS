/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiSceneManager[];
s32 UiSceneManager_PlayAnim();

void Hud_ShowGateScored(void) {
    UiSceneManager_PlayAnim(gUiSceneManager, 0xcf07cd91, 0x3e3460a8, 0xf5fda6b0, 0, 1);
}

#pragma thumb reset
