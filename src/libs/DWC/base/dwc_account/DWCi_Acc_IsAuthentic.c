/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_Acc_IsValidLoginId();

void DWCi_Acc_IsAuthentic(s32 p0) {
    DWCi_Acc_IsValidLoginId(((u8 *)p0 + 0x10));
}

#pragma thumb reset
