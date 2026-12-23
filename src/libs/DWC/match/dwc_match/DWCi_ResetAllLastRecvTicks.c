#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

s32 DWCi_NodeInfoList_GetCount(void);
W32Peer *DWCi_NodeInfoList_GetByIndex(s32 i);
void DWCi_ResetLastRecvTick(u8 id);

void DWCi_ResetAllLastRecvTicks(void) {
    s32 i;
    for (i = 0; i < DWCi_NodeInfoList_GetCount(); i++) {
        DWCi_ResetLastRecvTick(DWCi_NodeInfoList_GetByIndex(i)->unk16);
    }
}

#pragma thumb reset
