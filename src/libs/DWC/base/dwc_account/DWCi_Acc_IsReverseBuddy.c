/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_Acc_GetFlags();

s32 DWCi_Acc_IsReverseBuddy(void) {
    s32 t0 = DWCi_Acc_GetFlags();
    if ((t0 & 8) == 8) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
