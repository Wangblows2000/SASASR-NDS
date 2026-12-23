#include <nitro/types.h>
#include <w31/ctx454.h>

#pragma thumb on

BOOL DWCi_IsNodeListValid(void);
s32 DWC_GetAIDList(u8 **);
s32 DWCi_AidListToBitmap(u8 *, s32);

s32 DWC_GetAIDBitmap(void) {
    u8 *list;
    s32 n;
    if (sWork_dwc_main.p == 0 || !DWCi_IsNodeListValid()) {
        return 0;
    }
    n = DWC_GetAIDList(&list);
    return DWCi_AidListToBitmap(list, n);
}

#pragma thumb reset
