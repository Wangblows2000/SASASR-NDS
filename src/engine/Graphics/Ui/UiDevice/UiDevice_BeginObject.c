/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 UiRenderer_SetLayer();
extern u8 sBoundTexture[];

void UiDevice_BeginObject(void) {
    UiRenderer_SetLayer();
    *(u32 *)sBoundTexture = 0;
}

#pragma thumb reset
