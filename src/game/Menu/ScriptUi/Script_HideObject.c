/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiSceneManager[];
s32 UiSceneManager_HideObject();

void Script_HideObject(s32 p0, u8 *p1) {
    UiSceneManager_HideObject(gUiSceneManager, *(u32 *)*(u32 *)((u8 *)p1 + 0xc), 1);
}

#pragma thumb reset
