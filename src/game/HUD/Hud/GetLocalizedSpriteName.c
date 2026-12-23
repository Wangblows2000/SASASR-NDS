/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 STD_CopyString();
extern u8 gScreenManager[];
s32 ScreenManager_GetLanguageSuffix();
s32 STD_ConcatenateString();

void GetLocalizedSpriteName(s32 p0, s32 p1) {
    STD_CopyString(p1, p0, p0);
    s32 t0 = ScreenManager_GetLanguageSuffix(*(u32 *)gScreenManager);
    STD_ConcatenateString(p1, t0);
}

#pragma thumb reset
