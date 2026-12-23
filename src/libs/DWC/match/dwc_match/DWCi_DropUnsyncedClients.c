#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

BOOL DWCi_CloseClientsExcept(u32 a);
s32 DWCi_NodeInfoList_GetCount(void);
BOOL DWCi_IsNewNodeInfoValid(void);
u64 OS_GetTick(void);
void DWCi_SetMatchStatus(s32 a);
BOOL DWCi_CancelPreConnectedServerProcess(void *p);

BOOL DWCi_DropUnsyncedClients(void) {
    if (!DWCi_CloseClientsExcept(DWCi_GetMatchCnt()->unk650)) {
        return FALSE;
    }
    if (DWCi_NodeInfoList_GetCount() > 1 || DWCi_IsNewNodeInfoValid()) {
        u64 t = OS_GetTick();
        DWCi_GetMatchCnt()->unk658 = t;
        DWCi_SetMatchStatus(0x17);
    } else if (!DWCi_CancelPreConnectedServerProcess(DWCi_GetMatchCnt()->unk680)) {
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
