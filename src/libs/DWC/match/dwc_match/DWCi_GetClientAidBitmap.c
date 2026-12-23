#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

s32 DWCi_NodeInfoList_GetCount(void);
W32Peer *DWCi_NodeInfoList_GetByIndex(s32 i);

u32 DWCi_GetClientAidBitmap(BOOL self) {
    u32 m = 0;
    s32 i;
    for (i = 1; i < DWCi_NodeInfoList_GetCount(); i++) {
        m |= 1 << DWCi_NodeInfoList_GetByIndex(i)->unk16;
    }
    if (!self) {
        m |= 1 << DWCi_GetMatchCnt()->unk56A;
    }
    return m;
}

#pragma thumb reset
