#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

s32 DWCi_NodeInfoList_GetCount(void);
W32Peer *DWCi_NodeInfoList_GetByIndex(s32 i);
u32 DWC_GetAIDBitmap(void);
s32 DWCi_SendMatchCommand(s32 type, u32 a, u32 b, u16 c, void *d, s32 e);
BOOL DWCi_HandleMatchCommandError(void);
void DWCi_ResetPolling(void);

BOOL DWCi_SendNewHostPolling(void) {
    s32 n;
    s32 i;
    W32Peer *p;
    u32 tmp;
    DWCi_GetMatchCnt();
    n = DWCi_NodeInfoList_GetCount();
    for (i = 1; i < n; i++) {
        p = DWCi_NodeInfoList_GetByIndex(i);
        tmp = DWC_GetAIDBitmap();
        DWCi_SendMatchCommand((DWCi_GetMatchCnt()->unk788 & (1 << p->unk16)) ? 0x55 : 0x52, p->unk0, p->unk4, p->unkC, &tmp, 1);
        if (DWCi_HandleMatchCommandError()) {
            return FALSE;
        }
    }
    DWCi_ResetPolling();
    return TRUE;
}

#pragma thumb reset
