/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiSceneManager[];
s32 UiSceneManager_IsPointInPointer();
s32 ScriptVariant_SetInt();

void Script_IsPointInPointerArea(s32 p0, u8 *p1) {
    s32 t0 = UiSceneManager_IsPointInPointer(gUiSceneManager, *(u32 *)*(u32 *)((u8 *)p1 + 0xc), *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x4), *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x8));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset
