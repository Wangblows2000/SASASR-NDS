/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWC_AllocEx();

void DWCi_GsMemalign(s32 p0, s32 p1) {
    DWC_AllocEx(9, p1, p0);
}

#pragma thumb reset
