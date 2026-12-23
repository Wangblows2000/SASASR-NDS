#include <nitro/types.h>
#include <w33/dwc33.h>

#pragma thumb on

W33Obj *DWCi_GetMatchCnt(void);

BOOL DWCi_NodeInfoList_AddFront(W33Ent *e) {
    s32 i;
    if (DWCi_GetMatchCnt()->count == 32) {
        return FALSE;
    }
    for (i = DWCi_GetMatchCnt()->count; i > 0; i--) {
        DWCi_GetMatchCnt()->tab[i] = DWCi_GetMatchCnt()->tab[(u32)(i - 1)];
    }
    DWCi_GetMatchCnt()->tab[0] = *e;
    DWCi_GetMatchCnt()->count++;
    return TRUE;
}

#pragma thumb reset
