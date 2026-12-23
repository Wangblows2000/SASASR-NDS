#include <nitro/types.h>
#include <w31/ctx454.h>

#pragma thumb on

BOOL DWCi_IsNodeListValid(void);
s32 DWCi_NodeInfoList_GetCount(void);
u8 *DWCi_NodeInfoList_GetByIndex(s32);
void MI_CpuFill8(void *, u32, u32);
extern u8 sAidList_dwc_main[];

s32 DWC_GetAIDList(u8 **out) {
    s32 i;
    if (sWork_dwc_main.p == 0 || !DWCi_IsNodeListValid()) {
        return 0;
    }
    MI_CpuFill8(sAidList_dwc_main, 0, 0x20);
    for (i = 0; i < DWCi_NodeInfoList_GetCount(); i++) {
        sAidList_dwc_main[i] = DWCi_NodeInfoList_GetByIndex(i)[0x16];
    }
    *out = sAidList_dwc_main;
    return DWCi_NodeInfoList_GetCount();
}

#pragma thumb reset
