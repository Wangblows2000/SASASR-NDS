/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_Acc_GetFlag_DataType();

s32 DWCi_Acc_IsValidLoginId(void) {
    s32 t0 = DWCi_Acc_GetFlag_DataType();
    if (t0 == 1) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
