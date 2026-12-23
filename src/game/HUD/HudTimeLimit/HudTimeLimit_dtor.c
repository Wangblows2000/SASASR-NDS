/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 HudTimeLimit_vtable[];
extern u8 gUiSceneManager[];
s32 UiSceneManager_SetTextSource();

s32 HudTimeLimit_dtor(u8 *p0) {
    *(u32 *)p0 = (u32)HudTimeLimit_vtable;
    UiSceneManager_SetTextSource(gUiSceneManager, 0x522b6cb5, 0);
    return (s32)p0;
}

#pragma thumb reset
