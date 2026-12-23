/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sOamManagerMain[];
s32 NNS_G2dResetOamManagerBuffer();
extern u8 sOamManagerSub[];
extern u8 gSpriteRenderer[];
s32 NNS_G2dBeginRendering();

void SpriteRenderer_Begin(void) {
    NNS_G2dResetOamManagerBuffer(sOamManagerMain);
    NNS_G2dResetOamManagerBuffer(sOamManagerSub);
    NNS_G2dBeginRendering(gSpriteRenderer);
}

#pragma thumb reset
