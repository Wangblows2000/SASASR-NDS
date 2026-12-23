#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

BOOL DWCi_IsNewNodeInfoValid(void);
void DWCi_NodeInfoList_AddBack(void *p);
void DWCi_ClearNewNodeInfo(void);
s32 DWCi_NodeInfoList_GetCount(void);
void DWCi_NodeInfoList_AddFront(void *p);
W32Peer *DWCi_NodeInfoList_GetByProfileId(u32 id);
W32Peer *DWCi_NodeInfoList_GetByAid(u32 id);
s32 DWCi_CloseConnectionHardByAid(u32 id);

void DWCi_AddNewNodes(void) {
    W32Peer *p;
    W32Peer *q;
    if (DWCi_GetMatchCnt()->unk14 == 2) {
        if (DWCi_IsNewNodeInfoValid()) {
            DWCi_NodeInfoList_AddBack(&DWCi_GetMatchCnt()->unk554);
            DWCi_ClearNewNodeInfo();
        }
        return;
    }
    if (DWCi_NodeInfoList_GetCount() == 1) {
        DWCi_NodeInfoList_AddFront(&DWCi_GetMatchCnt()->unk554);
        DWCi_ClearNewNodeInfo();
        return;
    }
    p = &DWCi_GetMatchCnt()->unk57C;
    if (p->unk0 != 0) {
        q = DWCi_NodeInfoList_GetByProfileId(p->unk0);
        if (q != NULL) {
            DWCi_CloseConnectionHardByAid(q->unk16);
        }
        q = DWCi_NodeInfoList_GetByAid(p->unk16);
        if (q != NULL) {
            DWCi_CloseConnectionHardByAid(q->unk16);
        }
        DWCi_NodeInfoList_AddBack(p);
        p->unk0 = 0;
    }
}

#pragma thumb reset
