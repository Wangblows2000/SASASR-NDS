/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_SendReliable();

void DWC_SendReliable(s32 p0, s32 p1, s32 p2) {
    DWCi_SendReliable(1, p0, p1, p2);
}

#pragma thumb reset
