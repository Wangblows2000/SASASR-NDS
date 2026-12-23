/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sOamManagerMain[];
s32 NNS_G2dEntryOamManagerAffine();

void SpriteRenderer_EntryAffineMain(s32 p0) {
    NNS_G2dEntryOamManagerAffine(sOamManagerMain, p0);
}

#pragma thumb reset
