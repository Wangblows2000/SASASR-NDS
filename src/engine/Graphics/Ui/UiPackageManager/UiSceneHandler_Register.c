/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiSceneManager[];
s32 UiSceneManager_AddScenes();

void UiSceneHandler_Register(void) {
    UiSceneManager_AddScenes(gUiSceneManager);
}

#pragma thumb reset
