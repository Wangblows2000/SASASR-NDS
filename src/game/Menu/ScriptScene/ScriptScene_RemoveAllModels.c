/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gFrontEndScene[];
s32 FrontEndScene_Clear();

void ScriptScene_RemoveAllModels(void) {
    FrontEndScene_Clear(*(u32 *)gFrontEndScene);
}

#pragma thumb reset
