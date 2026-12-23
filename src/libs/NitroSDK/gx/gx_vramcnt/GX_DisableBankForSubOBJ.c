/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129538[];
s32 disableBankForX_();

void GX_DisableBankForSubOBJ(void) {
    disableBankForX_(data_02129538);
}

#pragma thumb reset
