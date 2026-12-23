/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_Acc_SetMaskBits();

void DWCi_Acc_SetFlags(s32 p0, s32 p1) {
    DWCi_Acc_SetMaskBits(p0, p1, 0xb, 0x1fffff);
}

#pragma thumb reset
