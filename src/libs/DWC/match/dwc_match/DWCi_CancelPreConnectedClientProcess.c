#include <nitro/types.h>

#pragma thumb on

u8 *DWCi_GetMatchCnt(void);
s32 DWCi_NodeInfoList_GetCount(void);
void DWCi_CloseAllConnections(void);
void DWCi_StopMatchingWithError(s32, s32);
s32 DWCi_StopMeshMaking(void);
void NNCancel(u32);
BOOL DWCi_IsFullmeshTopology(void);
BOOL DWCi_IsNewNodeInfoValid(void);
BOOL DWCi_GetConnectionEntryByProfileId(u32, u32);
void DWCi_CloseAllAndRestart(void);
void DWCi_SetMatchStatus(u32);
s32 DWCi_RetryReserving(u32);

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

s32 DWCi_CancelPreConnectedClientProcess(void) {
    s32 ret = 1;
    if (F32(0x798) != 0 || F8(0x15) == 3) {
        if (DWCi_NodeInfoList_GetCount() > 1) {
            DWCi_CloseAllConnections();
        }
        if (F32(0x798) != 0) {
            DWCi_StopMatchingWithError(0x15, -80432);
        } else {
            DWCi_StopMatchingWithError(0x15, -80430);
        }
        return 0;
    }
    if (DWCi_StopMeshMaking() == 1) {
        return ret;
    }
    if (F32(0x57c) != 0) {
        F32(0x57c) = 0;
    }
    if (F32(0x618) != 0) {
        NNCancel(F32(0x618));
        F32(0x618) = 0;
    }
    if ((DWCi_IsFullmeshTopology() && F8(0x62f) != 0) || (DWCi_IsNewNodeInfoValid() && DWCi_GetConnectionEntryByProfileId(F32(0x554), 1)) ||
        DWCi_NodeInfoList_GetCount() > 1) {
        DWCi_CloseAllAndRestart();
    } else {
        DWCi_SetMatchStatus(3);
        ret = DWCi_RetryReserving(0);
    }
    return ret;
}

#pragma thumb reset
