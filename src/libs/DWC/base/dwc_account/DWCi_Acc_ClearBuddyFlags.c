/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_Acc_GetFlags();
s32 DWCi_Acc_SetFlags();

void DWCi_Acc_ClearBuddyFlags(s32 p0) {
    s32 t0 = DWCi_Acc_GetFlags();
    DWCi_Acc_SetFlags(p0, (t0 & ~0x3c));
}

#pragma thumb reset
