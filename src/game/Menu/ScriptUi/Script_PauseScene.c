/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiSceneManager[];
s32 UiSceneManager_PauseScene();

void Script_PauseScene(s32 p0, u8 *p1) {
    UiSceneManager_PauseScene(gUiSceneManager, *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
}

#pragma thumb reset
