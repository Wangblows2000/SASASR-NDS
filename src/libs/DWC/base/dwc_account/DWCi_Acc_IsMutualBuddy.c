/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWC_IsBuddyFriendData();
s32 DWCi_Acc_IsReverseBuddy();

s32 DWCi_Acc_IsMutualBuddy(s32 p0) {
    s32 t0 = DWC_IsBuddyFriendData();
    if (t0 != 0) {
        s32 t1 = DWCi_Acc_IsReverseBuddy(p0);
        if (t1 != 0) {
            return 1;
        }
    }
    return 0;
}

#pragma thumb reset
