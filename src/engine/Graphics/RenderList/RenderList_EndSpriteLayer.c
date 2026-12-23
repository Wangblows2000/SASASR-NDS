/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SpriteRenderer_End();

void RenderList_EndSpriteLayer(void) {
    SpriteRenderer_End();
}

#pragma thumb reset
