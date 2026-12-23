/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNSi_G2dUnpackUserExCellAttrBank();

void UnPackExtendedData_(s32 p0) {
    NNSi_G2dUnpackUserExCellAttrBank(((u8 *)p0 + 0x8));
}

#pragma thumb reset
