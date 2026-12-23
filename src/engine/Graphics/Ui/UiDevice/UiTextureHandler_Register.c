/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiTextures[];
s32 UiTextureList_AddBlock();

void UiTextureHandler_Register(void) {
    UiTextureList_AddBlock(gUiTextures);
}

#pragma thumb reset
