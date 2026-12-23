/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiSceneManager[];
s32 UiSceneManager_GetText();
s32 VMRefString_Create();
s32 ScriptVariant_SetRefString();

void Script_GetObjectText(s32 p0, u8 *p1) {
    s32 t0 = UiSceneManager_GetText(gUiSceneManager, *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    if (t0 != 0) {
        s32 t1 = VMRefString_Create();
        ScriptVariant_SetRefString(((u8 *)p1 + 0x14), t1);
    }
}

#pragma thumb reset
