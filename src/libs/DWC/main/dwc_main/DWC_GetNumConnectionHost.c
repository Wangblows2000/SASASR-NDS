#include <nitro/types.h>
#include <w31/ctx454.h>

#pragma thumb on

BOOL DWCi_IsNodeListValid(void);
s32 DWCi_NodeInfoList_GetCount(void);

s32 DWC_GetNumConnectionHost(void) {
    if (sWork_dwc_main.p == 0 || !DWCi_IsNodeListValid()) {
        return 0;
    }
    return DWCi_NodeInfoList_GetCount();
}

#pragma thumb reset
