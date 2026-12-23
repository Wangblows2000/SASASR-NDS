/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212952c[];
s32 disableBankForX_();

void GX_DisableBankForTex(void) {
    disableBankForX_(data_0212952c);
}

#pragma thumb reset
