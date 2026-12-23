#include <nitro/types.h>
#include <w33/dwc33.h>

#pragma thumb on

W33Obj *DWCi_GetMatchCnt(void);

u8 DWCi_NodeInfoList_GetFreeAid(void) {
    u8 aid;
    s32 i;
    if (DWCi_GetMatchCnt()->count == 32) {
        return 0xff;
    }
    for (aid = 0; aid < 32; aid++) {
        for (i = 0; i < DWCi_GetMatchCnt()->count; i++) {
            if (aid == DWCi_GetMatchCnt()->tab[i].unk16) {
                break;
            }
        }
        if (i == DWCi_GetMatchCnt()->count) {
            return aid;
        }
    }
    return 0xff;
}

#pragma thumb reset
