/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sOamUpdatePending[];
extern u8 sOamManagerMain[];
s32 NNS_G2dApplyOamManagerToHW();
extern u8 sOamManagerSub[];

void SpriteRenderer_ApplyOam(void) {
    if (*(u8 *)sOamUpdatePending != 0) {
        NNS_G2dApplyOamManagerToHW(sOamManagerMain);
        NNS_G2dApplyOamManagerToHW(sOamManagerSub);
        *(u8 *)sOamUpdatePending = 0;
    }
}

#pragma thumb reset
