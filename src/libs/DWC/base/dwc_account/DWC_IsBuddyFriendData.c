/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_Acc_GetFlag_DataType();
s32 DWCi_Acc_GetFlags();

s32 DWC_IsBuddyFriendData(s32 p0) {
    s32 t0 = DWCi_Acc_GetFlag_DataType();
    if (t0 == 3) {
        s32 t1 = DWCi_Acc_GetFlags(p0);
        if ((t1 & 4) == 4) {
            return 1;
        }
        return 0;
    }
    return 0;
}

#pragma thumb reset
