/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

extern u8 gUiTextures[];
s32 UiTextureList_FindTexture();

s32 UiRenderer_HasTexture(void) {
    s32 t0 = UiTextureList_FindTexture(gUiTextures);
    return (t0 != 0);
}
