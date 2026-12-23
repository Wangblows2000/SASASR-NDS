/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129536[];
s32 disableBankForX_();

void GX_DisableBankForSubBG(void) {
    disableBankForX_(data_02129536);
}

#pragma thumb reset
