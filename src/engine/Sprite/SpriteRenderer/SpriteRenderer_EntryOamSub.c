/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sOamManagerSub[];
s32 NNS_G2dEntryOamManagerOamWithAffineIdx();

void SpriteRenderer_EntryOamSub(s32 p0, s32 p1) {
    NNS_G2dEntryOamManagerOamWithAffineIdx(sOamManagerSub, p0, p1);
}

#pragma thumb reset
