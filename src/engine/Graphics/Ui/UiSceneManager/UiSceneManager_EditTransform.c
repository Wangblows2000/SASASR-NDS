/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiObjects[];
s32 UiObjectRegistry_Find();
s32 UiObject_EditTransform();

s32 UiSceneManager_EditTransform(void) {
    s32 t0 = UiObjectRegistry_Find(gUiObjects);
    if (t0 != 0) {
        s32 t1 = UiObject_EditTransform();
        return t1;
    }
    return 0;
}

#pragma thumb reset
