/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWC_Free();

void DWCi_Prof_Free(void) {
    DWC_Free(0);
}

#pragma thumb reset
