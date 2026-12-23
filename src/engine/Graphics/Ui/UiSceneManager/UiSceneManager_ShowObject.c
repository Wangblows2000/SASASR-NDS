/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiObjects[];
s32 UiObjectRegistry_Find();

s32 UiSceneManager_ShowObject(s32 p0, s32 p1, s32 p2) {
    s32 t0 = UiObjectRegistry_Find(gUiObjects);
    if (t0 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x48))(t0, p2);
        return 1;
    }
    return 0;
}

#pragma thumb reset
