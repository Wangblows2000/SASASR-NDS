#include <nitro/types.h>
#include <w33/trans.h>

#pragma thumb on

u64 OS_GetTick(void);

BOOL DWC_SetRecvTimeoutTime(u8 aid, u32 v) {
    if (sTransWork_dwc_transport == NULL) {
        return FALSE;
    }
    sTransWork_dwc_transport->conn[aid].unk2C = v;
    *(u64 *)sTransWork_dwc_transport->conn[aid].time = OS_GetTick();
    return TRUE;
}

#pragma thumb reset
