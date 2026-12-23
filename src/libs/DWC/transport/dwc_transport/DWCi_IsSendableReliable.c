#include <nitro/types.h>

#pragma thumb on

BOOL DWCi_IsError(u8 aid);
BOOL DWC_IsValidAID(u8 aid);
BOOL DWCi_IsAidConnected(u8 aid);
s32 DWCi_GetSendState(u8 aid);
s32 DWCi_GetFreeSendBufSize(u8 aid);
s32 DWCi_GetRequiredSendBufSize(s32 type);
BOOL DWCi_IsSendQueueWritable(void);

BOOL DWCi_IsSendableReliable(u8 aid, s32 type) {
    if (DWCi_IsError(aid) || (type == 1 && !DWC_IsValidAID(aid))) {
        return FALSE;
    }
    if (!DWCi_IsAidConnected(aid)) {
        return FALSE;
    }
    if (DWCi_GetSendState(aid) == 1) {
        return FALSE;
    }
    if (DWCi_GetFreeSendBufSize(aid) < DWCi_GetRequiredSendBufSize(type)) {
        return FALSE;
    }
    if (DWCi_IsSendQueueWritable()) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
