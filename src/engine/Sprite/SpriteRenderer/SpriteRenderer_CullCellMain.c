/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SpriteRenderer_IsCellVisible();

void SpriteRenderer_CullCellMain(void) {
    SpriteRenderer_IsCellVisible();
}

#pragma thumb reset
