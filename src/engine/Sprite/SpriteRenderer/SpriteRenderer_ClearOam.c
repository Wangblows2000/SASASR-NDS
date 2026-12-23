/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sOamManagerMain[];
s32 NNS_G2dResetOamManagerBuffer();
s32 NNS_G2dApplyOamManagerToHW();
extern u8 sOamManagerSub[];

void SpriteRenderer_ClearOam(void) {
    NNS_G2dResetOamManagerBuffer(sOamManagerMain);
    NNS_G2dApplyOamManagerToHW(sOamManagerMain);
    NNS_G2dResetOamManagerBuffer(sOamManagerSub);
    NNS_G2dApplyOamManagerToHW(sOamManagerSub);
}

#pragma thumb reset
