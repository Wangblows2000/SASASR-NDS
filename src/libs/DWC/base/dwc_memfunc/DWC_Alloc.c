/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWC_AllocEx();

void DWC_Alloc(s32 p0, s32 p1) {
    DWC_AllocEx(p0, p1, 0x20);
}

#pragma thumb reset
