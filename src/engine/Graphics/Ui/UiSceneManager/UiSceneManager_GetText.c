/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiObjects[];
s32 UiObjectRegistry_FindText();

s32 UiSceneManager_GetText(void) {
    s32 t0 = UiObjectRegistry_FindText(gUiObjects);
    if (t0 != 0) {
        return *(u32 *)((u8 *)*(u32 *)((u8 *)t0 + 0x120) + 0x18);
    }
    return 0;
}

#pragma thumb reset
