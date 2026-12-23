/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiObjects[];
s32 UiObjectRegistry_FindPointer();
s32 UiPointer_ContainsPoint();

s32 UiSceneManager_IsPointInPointer(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = UiObjectRegistry_FindPointer(gUiObjects, p3);
    if (t0 != 0) {
        s32 t1 = UiPointer_ContainsPoint(t0, p1, p2);
        return t1;
    }
    return 0;
}

#pragma thumb reset
