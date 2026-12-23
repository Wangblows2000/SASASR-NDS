/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212952e[];
s32 disableBankForX_();

void GX_DisableBankForTexPltt(void) {
    disableBankForX_(data_0212952e);
}

#pragma thumb reset
