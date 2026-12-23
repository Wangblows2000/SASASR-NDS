/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiObjects[];
s32 UiObjectRegistry_FindTexture();
s32 UiTexture_SetTexture();

s32 UiSceneManager_SetTexture(s32 p0, s32 p1, s32 p2) {
    s32 t0 = UiObjectRegistry_FindTexture(gUiObjects);
    if (t0 != 0) {
        s32 t1 = UiTexture_SetTexture(t0, p2);
        return t1;
    }
    return 0;
}

#pragma thumb reset
