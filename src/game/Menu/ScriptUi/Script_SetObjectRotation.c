/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiSceneManager[];
s32 UiSceneManager_EditTransform();
s32 _ffix();

void Script_SetObjectRotation(s32 p0, u8 *p1) {
    s32 t0 = UiSceneManager_EditTransform(gUiSceneManager, *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    if (t0 != 0) {
        s32 t1 = _ffix(*(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x4));
        *(u32 *)((u8 *)t0 + 0x20) = t1;
    }
}

#pragma thumb reset
