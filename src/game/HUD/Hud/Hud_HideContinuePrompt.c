/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiSceneManager[];
s32 UiSceneManager_PlayAnim();

void Hud_HideContinuePrompt(void) {
    UiSceneManager_PlayAnim(gUiSceneManager, 0x9bcb8d2b, 0xd5af5591, 0xfbc94a42, 0, 1);
}

#pragma thumb reset
