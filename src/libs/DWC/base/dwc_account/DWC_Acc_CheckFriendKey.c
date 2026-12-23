#include <nitro/types.h>

#pragma thumb on

u64 DWC_Acc_CreateFriendKey(u32 id, u32 key, s32 mode);

BOOL DWC_Acc_CheckFriendKey(u64 v, u32 key, s32 mode) {
    BOOL ret = FALSE;
    if ((s32)(v & 0xffffffff) <= 0) {
        return ret;
    }
    if (DWC_Acc_CreateFriendKey(v & 0xffffffff, key, mode) == v) {
        ret = TRUE;
    }
    return ret;
}

#pragma thumb reset
