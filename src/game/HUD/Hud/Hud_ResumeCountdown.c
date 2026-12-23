/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiSceneManager[];
s32 UiSceneManager_ResumeAnim();

void Hud_ResumeCountdown(void) {
    UiSceneManager_ResumeAnim(gUiSceneManager, 0x5470613e);
}

#pragma thumb reset
