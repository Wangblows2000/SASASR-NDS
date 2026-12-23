/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGXState[];
s32 disableBankForX_();

void GX_DisableBankForLCDC(void) {
    disableBankForX_(gGXState);
}

#pragma thumb reset
