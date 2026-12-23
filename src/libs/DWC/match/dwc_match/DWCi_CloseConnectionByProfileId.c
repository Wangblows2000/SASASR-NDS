#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

u32 *DWCi_GetConnectionEntryByProfileId(void *id, s32 b);
void gt2CloseConnectionHard(u32 p);
void DWCi_NodeInfoList_RemoveByProfileId(void *id);

BOOL DWCi_CloseConnectionByProfileId(void *id) {
    u32 *p;
    BOOL r;
    DWCi_GetMatchCnt()->unk680 = id;
    p = DWCi_GetConnectionEntryByProfileId(id, 0);
    if (p != NULL) {
        W32Obj *o = DWCi_GetMatchCnt();
        r = TRUE;
        o->unk629 = r;
        gt2CloseConnectionHard(*p);
        DWCi_GetMatchCnt()->unk629 = 0;
        DWCi_NodeInfoList_RemoveByProfileId(id);
    } else {
        DWCi_NodeInfoList_RemoveByProfileId(id);
        r = FALSE;
    }
    return r;
}

#pragma thumb reset
