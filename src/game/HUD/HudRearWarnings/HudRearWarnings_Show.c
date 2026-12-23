/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiSceneManager[];
s32 UiSceneManager_ShowObject();

void HudRearWarnings_Show(void) {
    UiSceneManager_ShowObject(gUiSceneManager, 0x52aca70f, 1);
}

#pragma thumb reset
