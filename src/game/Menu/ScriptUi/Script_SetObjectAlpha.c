/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiSceneManager[];
s32 UiSceneManager_SetAnimOverrides();
s32 UiSceneManager_EditTransform();
s32 _fmul();
s32 _ffixu();

void Script_SetObjectAlpha(s32 p0, u8 *p1) {
    UiSceneManager_SetAnimOverrides(gUiSceneManager, *(u32 *)*(u32 *)((u8 *)p1 + 0xc), 0xf0);
    s32 t0 = UiSceneManager_EditTransform(gUiSceneManager, *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    if (t0 != 0) {
        _fmul(0x437f0000, *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x4));
        s32 t1 = _ffixu();
        *(u8 *)((u8 *)t0 + 0xb) = t1;
    }
}

#pragma thumb reset
