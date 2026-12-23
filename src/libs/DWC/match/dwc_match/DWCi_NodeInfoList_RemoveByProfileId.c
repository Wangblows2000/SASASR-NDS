#include <nitro/types.h>
#include <w33/dwc33.h>

#pragma thumb on

W33Obj *DWCi_GetMatchCnt(void);

BOOL DWCi_NodeInfoList_RemoveByProfileId(u32 key) {
    s32 i;
    if (DWCi_GetMatchCnt()->count == 0) {
        return FALSE;
    }
    for (i = 0; i < DWCi_GetMatchCnt()->count; i++) {
        if (key == DWCi_GetMatchCnt()->tab[i].unk0) {
            break;
        }
    }
    if (i == DWCi_GetMatchCnt()->count) {
        return FALSE;
    }
    for (; i < DWCi_GetMatchCnt()->count - 1; i++) {
        DWCi_GetMatchCnt()->tab[i] = DWCi_GetMatchCnt()->tab[(u32)(i + 1)];
    }
    DWCi_GetMatchCnt()->count--;
    return TRUE;
}

#pragma thumb reset
