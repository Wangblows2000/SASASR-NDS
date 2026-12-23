/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212952a[];
s32 disableBankForX_();

void GX_DisableBankForARM7(void) {
    disableBankForX_(data_0212952a);
}

#pragma thumb reset
