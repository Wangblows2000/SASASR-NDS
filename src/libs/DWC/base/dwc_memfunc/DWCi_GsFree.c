/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWC_Free();

void DWCi_GsFree(s32 p0) {
    DWC_Free(9, p0, 0);
}

#pragma thumb reset
