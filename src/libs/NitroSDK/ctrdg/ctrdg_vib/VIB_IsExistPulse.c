/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 CTRDG_IsBitID();

void VIB_IsExistPulse(void) {
    CTRDG_IsBitID(2);
}

#pragma thumb reset
