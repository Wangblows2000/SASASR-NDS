/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129530[];
s32 disableBankForX_();

void GX_DisableBankForClearImage(void) {
    disableBankForX_(data_02129530);
}

#pragma thumb reset
