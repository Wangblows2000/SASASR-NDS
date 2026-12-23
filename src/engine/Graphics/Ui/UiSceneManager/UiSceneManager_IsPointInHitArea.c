/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiObjects[];
s32 UiObjectRegistry_Find();
s32 UiPointer_ContainsPoint();

s32 UiSceneManager_IsPointInHitArea(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = UiObjectRegistry_Find(gUiObjects, p3);
    if (t0 != 0) {
        s32 t1 = *(u32 *)(t0 + 0xe4);
        if (t1 != 0) {
            s32 t2 = UiPointer_ContainsPoint(t1, p1, p2);
            return t2;
        }
    }
    return 0;
}

#pragma thumb reset
