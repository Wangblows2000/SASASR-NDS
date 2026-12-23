/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_Acc_GetFlags();

s32 DWCi_Acc_GetFlag_DataType(void) {
    s32 t0 = DWCi_Acc_GetFlags();
    return (t0 & 3);
}

#pragma thumb reset
