#include <nitro/types.h>

s32 DWCi_Acc_GetFlag_DataType(void *p);
u64 DWCi_Acc_GetFriendKey(const void *p);

#pragma thumb on
u64 DWC_GetFriendKey(void *o) {
    if (DWCi_Acc_GetFlag_DataType(o) == 2) {
        return DWCi_Acc_GetFriendKey(o);
    }
    return 0;
}
#pragma thumb reset
