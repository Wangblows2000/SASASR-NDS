#include <nitro/types.h>

#pragma thumb on

BOOL DWC_Acc_CheckFriendKey(u64 v, u32 key, s32 mode);

u32 DWC_Acc_FriendKeyToGsProfileId(u64 v, u32 key) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (DWC_Acc_CheckFriendKey(v, key, i)) {
            return v & 0xffffffff;
        }
    }
    return 0;
}

#pragma thumb reset
