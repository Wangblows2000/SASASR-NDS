/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiSceneManager[];
s32 UiSceneManager_PauseAnim();

void Hud_PauseCountdown(void) {
    UiSceneManager_PauseAnim(gUiSceneManager, 0x5470613e);
}

#pragma thumb reset
