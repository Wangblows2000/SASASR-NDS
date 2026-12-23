/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiObjects[];
s32 UiObjectRegistry_FindText();

s32 UiSceneManager_SetTextSource(s32 p0, s32 p1, s32 p2) {
    s32 t0 = UiObjectRegistry_FindText(gUiObjects);
    if (t0 != 0) {
        *(u32 *)((u8 *)t0 + 0x11c) = p2;
        return 1;
    }
    return 0;
}

#pragma thumb reset
