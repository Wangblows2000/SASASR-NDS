/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129526[];
s32 resetBankForX_();

void GX_ResetBankForBG(void) {
    resetBankForX_(data_02129526);
}

#pragma thumb reset
