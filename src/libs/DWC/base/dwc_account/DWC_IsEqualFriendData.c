#include <nitro/types.h>

#pragma thumb on

s32 DWCi_Acc_GetFlag_DataType(void *p);
s32 DWCi_Acc_GetGsProfileId(void *p);
u64 DWCi_Acc_GetUserId(void *p);
s32 DWCi_Acc_GetPlayerId(void *p);
u64 DWCi_Acc_GetFriendKey(void *p);

BOOL DWC_IsEqualFriendData(void *a, void *b) {
    s32 t = DWCi_Acc_GetFlag_DataType(a);
    if (t != DWCi_Acc_GetFlag_DataType(b)) {
        return FALSE;
    }
    if (t == 3) {
        if (DWCi_Acc_GetGsProfileId(a) == DWCi_Acc_GetGsProfileId(b)) {
            return TRUE;
        }
        return FALSE;
    }
    if (t == 1) {
        if (DWCi_Acc_GetUserId(a) == DWCi_Acc_GetUserId(b) && DWCi_Acc_GetPlayerId(a) == DWCi_Acc_GetPlayerId(b)) {
            return TRUE;
        }
        return FALSE;
    }
    if (t == 2) {
        if (DWCi_Acc_GetFriendKey(a) == DWCi_Acc_GetFriendKey(b)) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

#pragma thumb reset
