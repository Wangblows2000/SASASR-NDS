/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_Acc_SetMaskBits();

void DWCi_Acc_SetUserId(u8 *p0, s32 p1, s32 p2) {
    DWCi_Acc_SetMaskBits(p0, p2, 0, 0x7ff);
    *(u32 *)((u8 *)p0 + 0x4) = p1;
}

#pragma thumb reset
