/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiTextures[];
s32 UiTextureList_RemoveBlock();

void UiTextureHandler_Unregister(void) {
    UiTextureList_RemoveBlock(gUiTextures);
}

#pragma thumb reset
