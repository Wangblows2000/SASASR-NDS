/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWC_Realloc();

void DWCi_GsRealloc(s32 p0, s32 p1) {
    DWC_Realloc(9, p0, p1, p1);
}

#pragma thumb reset
