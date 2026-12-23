/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiSceneManager[];
s32 UiSceneManager_RemoveScenes();

void UiSceneHandler_Unregister(void) {
    UiSceneManager_RemoveScenes(gUiSceneManager);
}

#pragma thumb reset
