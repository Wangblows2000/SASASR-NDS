/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiSceneManager[];
s32 UiSceneManager_SetAnimProgress();

void Hud_HideGateInstruction(void) {
    UiSceneManager_SetAnimProgress(gUiSceneManager, 0xa443f70, 0xf5fda6b0, 0xf5fda6b0, 0);
}

#pragma thumb reset
