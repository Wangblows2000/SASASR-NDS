#include <nitro/types.h>
#include <w33/dwc33.h>

#pragma thumb on

W33Obj *DWCi_GetMatchCnt(void);

BOOL DWCi_NodeInfoList_AddBack(W33Ent *e) {
    if (DWCi_GetMatchCnt()->count == 32) {
        return FALSE;
    }
    DWCi_GetMatchCnt()->tab[DWCi_GetMatchCnt()->count] = *e;
    DWCi_GetMatchCnt()->count++;
    return TRUE;
}

#pragma thumb reset
