#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

s32 DWCi_GetHostState(void);
s32 DWCi_NodeInfoList_GetCount(void);
BOOL DWCi_IsNewNodeInfoValid(void);
W32Peer *DWCi_NodeInfoList_GetByIndex(s32 i);
void DWCi_SendMatchSynPacket(u8 id, s32 b);
void DWCi_SetMatchStatus(s32 a);

void DWCi_SendMatchSynAckToAll(void) {
    s32 i;
    if (DWCi_GetHostState() == 2) {
        for (i = 1; i < DWCi_NodeInfoList_GetCount(); i++) {
            DWCi_SendMatchSynPacket(DWCi_NodeInfoList_GetByIndex(i)->unk16, 4);
        }
        if (DWCi_IsNewNodeInfoValid()) {
            DWCi_SendMatchSynPacket(DWCi_GetMatchCnt()->unk56A, 4);
        }
        DWCi_SetMatchStatus(0x14);
    }
}

#pragma thumb reset
