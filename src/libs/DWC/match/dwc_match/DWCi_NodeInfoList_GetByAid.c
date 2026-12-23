#include <nitro/types.h>
#include <w33/dwc33.h>

#pragma thumb on

W33Obj *DWCi_GetMatchCnt(void);

W33Ent *DWCi_NodeInfoList_GetByAid(u8 aid) {
    s32 i;
    for (i = 0; i < DWCi_GetMatchCnt()->count; i++) {
        if (aid == DWCi_GetMatchCnt()->tab[i].unk16) {
            return &DWCi_GetMatchCnt()->tab[i];
        }
    }
    return NULL;
}

#pragma thumb reset
