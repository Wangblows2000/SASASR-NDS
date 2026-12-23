/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiSceneManager[];
s32 UiSceneManager_EditTransform();
s32 _fdiv();
s32 _ffix();

void Script_SetObjectPosition(s32 p0, u8 *p1) {
    s32 t0 = UiSceneManager_EditTransform(gUiSceneManager, *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    if (t0 != 0) {
        _fdiv(*(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x4), 0x44f00000);
        s32 t1 = _ffix();
        *(u32 *)((u8 *)t0 + 0xc) = t1;
        _fdiv(*(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x8), 0x44870000);
        s32 t2 = _ffix();
        *(u32 *)((u8 *)t0 + 0x10) = t2;
    }
}

#pragma thumb reset
