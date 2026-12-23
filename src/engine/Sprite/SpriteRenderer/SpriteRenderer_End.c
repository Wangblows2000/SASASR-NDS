/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_G2dEndRendering();
extern u8 sOamUpdatePending[];

void SpriteRenderer_End(void) {
    NNS_G2dEndRendering();
    *(u8 *)sOamUpdatePending = 1;
}

#pragma thumb reset
